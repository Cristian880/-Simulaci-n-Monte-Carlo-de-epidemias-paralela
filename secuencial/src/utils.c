#include "../include/utils.h"
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>
#include <sys/time.h>

FILE* abrir_archivo(const char* nombre, const char* modo) {
    FILE* f = fopen(nombre, modo);
    if (!f) {
        fprintf(stderr, "Error: No se pudo abrir archivo %s\n", nombre);
        exit(1);
    }
    return f;
}

void crear_directorio(const char* nombre) {
    mkdir(nombre, 0755);
}
double obtener_tiempo() {
#if defined(CLOCK_MONOTONIC)
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1e9;
#else
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec + tv.tv_usec / 1e6;
#endif
}


void imprimir_progreso(int dia, int total_dias) {
    int porcentaje = (dia * 100) / total_dias;
    printf("\rProgreso: [");
    for (int i = 0; i < 50; i++) {
        if (i < porcentaje / 2) printf("=");
        else printf(" ");
    }
    printf("] %3d%%", porcentaje);
    fflush(stdout);
}

void inicializar_random(unsigned int seed) {
    srand(seed);
}

int random_int(int min, int max) {
    return min + rand() % (max - min + 1);
}

double random_double() {
    return (double)rand() / (RAND_MAX + 1.0);
}
