#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <math.h>
#include "graphics.h"

#include <sys/time.h>

double get_wall_seconds() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec + (double)tv.tv_usec / 1000000;
}

void log_result(const char *filename,
    double runtime,
    int N,
    const char *version,
    const int nsteps)
{
FILE *f = fopen(filename, "a");
if (!f) {
perror("fopen");
return;
}

fprintf(f, "%.15f %d %s %d\n", runtime, N, version, nsteps);
fclose(f);
}

// graphic +++
const float circleRadius=0.005, circleColor=0;
const int windowWidth=800;

void keep_within_box(float* xA, float* yA) {
  if(*xA > 1)
    *xA = 0;
  if(*yA > 1)
    *yA = 0;
}

// graphic ---

typedef struct {
    double pos_x;
    double pos_y;
    double mass;
    double vel_x;
    double vel_y;
    double brightness;
} Particle;

Particle* read_configuration(char* fileName, int N)
{
    FILE *fp;
    fp = fopen(fileName, "r");

    if (fp == NULL) {
        printf("open file error\n");
        return NULL;
    }

    Particle* particles = (Particle*)malloc(N * sizeof(Particle));

    for (int i = 0; i < N; i++)
    {   
        if (fread(&particles[i], sizeof(Particle), 1, fp) != 1)
        {
            printf("fread failed at particle %d\n", i);
            exit(EXIT_FAILURE);
        }
        // printf("Read file: Particel%d: mass(%.2f) pos(%.2f, %.2f) vel(%.2f, %.2f) brightness(%.2f)\n", i, particles[i].mass,
        //     particles[i].pos_x, particles[i].pos_y, particles[i].vel_x, particles[i].vel_y, particles[i].brightness);
    }

    fclose(fp);
    return particles;
}

void update_particles(int N, Particle*  particles, Particle*  particles_next, double delta_t)
{

    const double G = 100.0 / (double)N;
    const double epsilon = 1e-3;
    Particle * restrict p  = particles;
    Particle * restrict pn = particles_next;

    double * restrict f_x_ij = calloc((size_t)N, sizeof *f_x_ij);
    double * restrict f_y_ij = calloc((size_t)N, sizeof *f_y_ij);

    // Allocate once, reuse (IMPORTANT)
    double * restrict tmp_fx = calloc((size_t)N, sizeof *tmp_fx);
    double * restrict tmp_fy = calloc((size_t)N, sizeof *tmp_fy);
    for (int i = 0; i < N; i++)
    {        
        //Copy particle[i] to local variables avoiding reading memory each time
        const double pos_x_i = p[i].pos_x;
        const double pos_y_i = p[i].pos_y;
        const double vel_x_i = p[i].vel_x;
        const double vel_y_i = p[i].vel_y;
        const double mass_i  = p[i].mass;
        // j starts from i+1 to calculate each particle pair only once
        double fxi = 0.0;
        double fyi = 0.0;

        for (int j = i+1; j < N; j++)
        {
            const double mass_j  = p[j].mass;
            const double pos_x_j = p[j].pos_x;
            const double pos_y_j = p[j].pos_y;

            const double r_x = pos_x_i - pos_x_j;
            const double r_y = pos_y_i - pos_y_j;

            const double r = sqrt(r_x*r_x + r_y*r_y);
            const double inv = 1.0 / ((r + epsilon) * (r + epsilon) * (r + epsilon));
            // Update forces symmetrically for both particles: F_ij = -F_ji
            fxi += mass_j * inv * r_x;
            fyi += mass_j * inv * r_y;

            // store-only (no +=)
            tmp_fx[j] = -mass_i * inv * r_x;
            tmp_fy[j] = -mass_i * inv * r_y;
        }
        
        for (int j = i + 1; j < N; j++) {
            f_x_ij[j] += tmp_fx[j];
            f_y_ij[j] += tmp_fy[j];
        }

        f_x_ij[i] += fxi;
        f_y_ij[i] += fyi;

        double F_x = -G * mass_i * f_x_ij[i];
        double F_y = -G * mass_i * f_y_ij[i];
        double mass_i_div = 1.0f / mass_i;
        double vel_x_next = vel_x_i + delta_t * F_x * mass_i_div;
        double vel_y_next = vel_y_i + delta_t * F_y * mass_i_div;
        double pos_x_next = pos_x_i + delta_t * vel_x_next;
        double pos_y_next = pos_y_i + delta_t * vel_y_next;

        // update
        pn[i].pos_x = pos_x_next;
        pn[i].pos_y = pos_y_next;
        pn[i].vel_x = vel_x_next;
        pn[i].vel_y = vel_y_next;
    }

    free(tmp_fx);
    free(tmp_fy);
    free(f_x_ij);
    free(f_y_ij);
    tmp_fy = NULL;
    tmp_fx = NULL;
    f_x_ij = NULL;
    f_y_ij = NULL;
}

void write_history(FILE* fp, int N, Particle* particles)
{
    for (int i = 0; i < N; i++)
    {
        fwrite(&particles[i].pos_x, sizeof(double), 1, fp);
        fwrite(&particles[i].pos_y, sizeof(double), 1, fp);
        fwrite(&particles[i].mass, sizeof(double), 1, fp);
        fwrite(&particles[i].vel_x, sizeof(double), 1, fp);
        fwrite(&particles[i].vel_y, sizeof(double), 1, fp);
        fwrite(&particles[i].brightness, sizeof(double), 1, fp);
    }
}

int main(int argc, char *argv[]) {
    
    if (argc <= 5)
    {
        printf("Not enough input!\n");
        return 0;
    }

    const char *version_name = argv[6];
    const double start = get_wall_seconds();

    int N  = atoi(argv[1]);
    char* filename = argv[2];
    int nsteps = atoi(argv[3]);
    double delta_t = strtod(argv[4], NULL);
    bool en_graphics = (strcmp(argv[5], "1") == 0);

    FILE *fp = fopen("result.gal", "wb");

    Particle* particles = read_configuration(filename, N);
    fclose(fp);
    Particle* particles_next = (Particle*)malloc(N * sizeof(Particle));
    memcpy(particles_next, particles, N * sizeof(Particle));

    if (en_graphics)
    {
        float L=1, W=1;
        InitializeGraphics(argv[0], windowWidth, windowWidth/2);
        SetCAxes(0,1);

        for (int step = 0; step < nsteps; step++)
        {
            ClearScreen();
            for (int i = 0; i < N; i++)
            {
                DrawCircle(particles[i].pos_x, particles[i].pos_y, L, W, circleRadius, 1.0/(N+2)*(i+1));
            }

            update_particles(N, particles, particles_next, delta_t);
            memcpy(particles, particles_next, N * sizeof(Particle));

            Refresh();
            usleep(10000);
        }
        FlushDisplay();
        CloseDisplay();
    }
    else
    {
        for (int step = 0; step < nsteps; step++)
        {
            update_particles(N, particles, particles_next, delta_t);
            memcpy(particles, particles_next, N * sizeof(Particle));
        }
    }
    
    
    // To do
    // free struct Particle
    free(particles);
    free(particles_next);

    particles = NULL;
    particles_next = NULL;

    const double runtime = get_wall_seconds() - start;
    log_result("timings.txt", runtime, N, version_name, nsteps);
    return 0;

}

// Suggestions to improve the code
// Malloc one big thing for the full simulation, i.e. this can be pre-computed
// Then just move pointers around instead
// Will this code vectorize properly? Vectorization should ideally happen in calcuations
// All things that does not change should be const int or whatever
// Is it better to utilize global variables?

// Say its stored in a mtrx, each time step along the i row and each particle in the J:th row
