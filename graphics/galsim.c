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
    const char *version)
{
FILE *f = fopen(filename, "a");
if (!f) {
perror("fopen");
return;
}

fprintf(f, "%f %d %s\n", runtime, N, version);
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
    const double mass;
    double vel_x;
    double vel_y;
    double brightness;
} Particle;

Particle* read_configuration(const char* fileName, const int N) {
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
    }

    fclose(fp);
    return particles;
}

void update_particles(const int N, Particle*  particles, Particle*  particles_next, const double delta_t, const double G, const double epsilon, double *f_x_ij, double* f_y_ij) {

    memset(f_x_ij, 0, N*sizeof(double));
    memset(f_y_ij, 0, N*sizeof(double));
    for (int i = 0; i < N; i++)
    {        
        //Copy particle[i] to local variables avoiding reading memory each time
        const double pos_x_i = particles[i].pos_x; 
        const double pos_y_i = particles[i].pos_y;
        const double vel_x_i = particles[i].vel_x;
        const double vel_y_i = particles[i].vel_y;
        const double mass_i = particles[i].mass;

        // j starts from i+1 to calculate each particle pair only once
        for (int j = i+1; j < N; j++)
        {
            const double mass_j = particles[j].mass;
            const double pos_x_j = particles[j].pos_x; //these are only used once, no, benefit to using them
            const double pos_y_j = particles[j].pos_y;
    
            const double r_x = pos_x_i - pos_x_j;
            const double r_y = pos_y_i - pos_y_j;
            const double r_ij_mag = sqrt(r_x*r_x + r_y*r_y) + epsilon; // is sqrt really needed ??
            const double div = 1/((r_ij_mag)*(r_ij_mag)*(r_ij_mag));
            // Update forces symmetrically for both particles: F_ij = -F_ji
            f_x_ij[i] += mass_j * div * r_x;
            f_y_ij[i] += mass_j * div * r_y;
            f_x_ij[j] += - mass_i * div * r_x;
            f_y_ij[j] += - mass_i * div * r_y; //the f things holds the whole next state pretty much, could use global holder for the forces and then do the same thing, avoids calloc calls atleast, maybe do one big for x and y, to ensure memory is contigious
        }

        const double F_x = -G * mass_i * f_x_ij[i];
        const double F_y = -G * mass_i * f_y_ij[i];
        const double mass_i_div = 1.0f / mass_i;
        const double vel_x_next = vel_x_i + delta_t * F_x * mass_i_div;
        const double vel_y_next = vel_y_i + delta_t * F_y * mass_i_div; // last four definitons isnt used, save 4x mem
        const double pos_x_next = pos_x_i + delta_t * vel_x_next;
        const double pos_y_next = pos_y_i + delta_t * vel_y_next;

        // update
        particles_next[i].pos_x = pos_x_next;
        particles_next[i].pos_y = pos_y_next;
        particles_next[i].vel_x = vel_x_next;
        particles_next[i].vel_y = vel_y_next;
    }
}

void write_history(FILE* fp, int N, Particle* particles) {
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


    // Runtime and compile time constants
    const int N  = atoi(argv[1]);
    const char* filename = argv[2];
    const int nsteps = atoi(argv[3]);
    const double delta_t = strtod(argv[4], NULL);
    const bool en_graphics = (strcmp(argv[5], "1") == 0);
    const double G = 100.0f/N; const double epsilon = 1e-3; // in this case epsilon is really compile time constant

    double* f_x_ij = (double*)malloc(N*sizeof(double));
    double* f_y_ij = (double*)malloc(N*sizeof(double)); // These are used to efficiently pre-compute forces, want to avoid calloc -> memset inside loop is used to reset the arrays

    FILE *fp = fopen("result.gal", "wb");

    Particle *particles = read_configuration(filename, N); // current state
    Particle *particles_next = (Particle*)malloc(N * sizeof(Particle)); // next state
    Particle *tmp; // tmp ptr for swapping of pointers
    memcpy(particles_next, particles, N * sizeof(Particle)); // fucking brightness need it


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

            update_particles(N, particles, particles_next, delta_t, G, epsilon, f_x_ij, f_y_ij);
            tmp = particles;
            particles = particles_next;
            particles_next = tmp;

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
            update_particles(N, particles, particles_next, delta_t, G, epsilon, f_x_ij, f_y_ij);
            tmp = particles;
            particles = particles_next;
            particles_next = tmp;
        }
    }
    
    write_history(fp, N, particles);
    
    // To do
    // free struct Particle
    free(particles);
    free(particles_next);
    free(f_x_ij);
    free(f_y_ij);
    particles = NULL;
    particles_next = NULL;
    f_y_ij = NULL; f_x_ij = NULL;

    const double runtime = get_wall_seconds() - start;
    log_result("timings.txt", runtime, N, version_name);
    return 0;

}

// Suggestions to improve the code
// Malloc one big thing for the full simulation, i.e. this can be pre-computed
// Then just move pointers around instead
// Will this code vectorize properly? Vectorization should ideally happen in calcuations
// All things that does not change should be const int or whatever
// Is it better to utilize global variables?

// Say its stored in a mtrx, each time step along the i row and each particle in the J:th row
// move out some constants, avoiding the whole recalculate G, epsilon etc, shebang thing