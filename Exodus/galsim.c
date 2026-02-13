#include "graphics.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

const float circleRadius=0.025, circleColor=0;
const int windowWidth=800;

typedef struct {
    double *x;
    double *y;
    double *mass;
    double *dx;
    double *dy;
    double *brightness;
} Gal_state;

Gal_state* read_state_config(const char* filename, const int N) {

    return NULL;
}

Gal_state* init_state(const int N) {

    Gal_state* state = (Gal_state*)malloc(sizeof(Gal_state));

    state->x = (double*)malloc(N*sizeof(double));
    state->y = (double*)malloc(N*sizeof(double));
    state->mass = (double*)malloc(N*sizeof(double));
    state->dx = (double*)malloc(N*sizeof(double));
    state->dy = (double*)malloc(N*sizeof(double));
    state->brightness = (double*)malloc(N*sizeof(double));

    return state;
}

void* free_state_memory(Gal_state* state) {

    return NULL;
}


int main(int argc, char *argv[]) {

    if (argc < 6) {
	printf("Too few arguments %d\n Nparticles path_to_file Ntimesteps timestepsize ", argc-1);
    }

    const int N = atoi(argv[1]);
    const char *filename = argv[2];
    const int nsteps = atoi(argv[3]);
    const double stepsize = strtod(argv[4], NULL);
    const int graphics = atoi(argv[5]); 


    // Load the file strucutre
    

  return 0;
}

