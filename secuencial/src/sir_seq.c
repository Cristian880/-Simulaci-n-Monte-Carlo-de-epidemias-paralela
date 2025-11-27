#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "../include/sir.h"
#include "../include/utils.h"

GrillaSIR* crear_grilla(int size) {
    GrillaSIR* grilla = malloc(sizeof(GrillaSIR));
    grilla->size = size;
    grilla->S = malloc(size * sizeof(int*));
    grilla->I = malloc(size * sizeof(int*));
    grilla->R = malloc(size * sizeof(int*));
    for (int i = 0; i < size; i++) {
        grilla->S[i] = calloc(size, sizeof(int));
        grilla->I[i] = calloc(size, sizeof(int));
        grilla->R[i] = calloc(size, sizeof(int));
    }
    return grilla;
}

void liberar_grilla(GrillaSIR* grilla) {
    for (int i = 0; i < grilla->size; i++) {
        free(grilla->S[i]);
        free(grilla->I[i]);
        free(grilla->R[i]);
    }
    free(grilla->S);
    free(grilla->I);
    free(grilla->R);
    free(grilla);
}

void inicializar_grilla(GrillaSIR* grilla, int infectados) {
    for (int i = 0; i < grilla->size; i++) {
        for (int j = 0; j < grilla->size; j++) {
            grilla->S[i][j] = 1;
            grilla->I[i][j] = 0;
            grilla->R[i][j] = 0;
        }
    }
    for (int k = 0; k < infectados; k++) {
        int i = random_int(0, grilla->size - 1);
        int j = random_int(0, grilla->size - 1);
        grilla->S[i][j] = 0;
        grilla->I[i][j] = 1;
    }
}

void simular_dia(GrillaSIR* grilla, ParametrosSIR params, int dia) {
    int size = grilla->size;
    int **nuevos_I = malloc(size * sizeof(int*));
    int **nuevos_R = malloc(size * sizeof(int*));
    
    for (int i = 0; i < size; i++) {
        nuevos_I[i] = calloc(size, sizeof(int));
        nuevos_R[i] = calloc(size, sizeof(int));
    }
    
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (grilla->I[i][j] == 1) {
                double prob_recuperacion = params.gamma * params.dt;
                if (random_double() < prob_recuperacion) {
                    nuevos_R[i][j] = 1;
                }
            }
            
            if (grilla->S[i][j] == 1) {
                int vecinos_infectados = 0;
                for (int di = -1; di <= 1; di++) {
                    for (int dj = -1; dj <= 1; dj++) {
                        if (di == 0 && dj == 0) continue;
                        int ni = (i + di + size) % size;
                        int nj = (j + dj + size) % size;
                        if (grilla->I[ni][nj] == 1) {
                            vecinos_infectados++;
                        }
                    }
                }
                
                if (vecinos_infectados > 0) {
                    double prob_infeccion = 1.0 - exp(-params.beta * vecinos_infectados * params.dt);
                    if (random_double() < prob_infeccion) {
                        nuevos_I[i][j] = 1;
                    }
                }
            }
        }
    }
    
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (nuevos_R[i][j] == 1) {
                grilla->I[i][j] = 0;
                grilla->R[i][j] = 1;
            }
            if (nuevos_I[i][j] == 1) {
                grilla->S[i][j] = 0;
                grilla->I[i][j] = 1;
            }
        }
    }
    
    for (int i = 0; i < size; i++) {
        free(nuevos_I[i]);
        free(nuevos_R[i]);
    }
    free(nuevos_I);
    free(nuevos_R);
}

void calcular_estadisticas(GrillaSIR* grilla, int* S, int* I, int* R) {
    *S = *I = *R = 0;
    for (int i = 0; i < grilla->size; i++) {
        for (int j = 0; j < grilla->size; j++) {
            *S += grilla->S[i][j];
            *I += grilla->I[i][j];
            *R += grilla->R[i][j];
        }
    }
}

void guardar_snapshot(GrillaSIR* grilla, int dia, const char* carpeta) {
    char nombre[256];
    snprintf(nombre, sizeof(nombre), "%s/snapshot_dia_%d.csv", carpeta, dia);
    FILE* f = fopen(nombre, "w");
    if (!f) return;
    fprintf(f, "i,j,S,I,R\n");
    for (int i = 0; i < grilla->size; i++) {
        for (int j = 0; j < grilla->size; j++) {
            fprintf(f, "%d,%d,%d,%d,%d\n", i, j, 
                    grilla->S[i][j], grilla->I[i][j], grilla->R[i][j]);
        }
    }
    fclose(f);
}

int main() {
    printf("=== Simulación SIR Secuencial ===\n\n");
    
    ParametrosSIR params = {
        .beta = 0.5,
        .gamma = 0.1,
        .grid_size = 50,
        .dias = 100,
        .dt = 1.0
    };
    
    params.N = params.grid_size * params.grid_size;
    int infectados_iniciales = params.N / 100;
    
    printf("Parámetros:\n");
    printf("  Grid: %dx%d (N=%d)\n", params.grid_size, params.grid_size, params.N);
    printf("  Beta: %.3f, Gamma: %.3f\n", params.beta, params.gamma);
    printf("  Días: %d\n", params.dias);
    printf("  Infectados iniciales: %d\n\n", infectados_iniciales);
    
    inicializar_random(42);
    GrillaSIR* grilla = crear_grilla(params.grid_size);
    inicializar_grilla(grilla, infectados_iniciales);
    
    double tiempo_inicio = obtener_tiempo();
    
    for (int dia = 0; dia < params.dias; dia++) {
        int S, I, R;
        calcular_estadisticas(grilla, &S, &I, &R);
        
        if (dia % 10 == 0) {
            printf("Día %3d: S=%5d, I=%5d, R=%5d\n", dia, S, I, R);
        }
        
        simular_dia(grilla, params, dia);
    }
    
    double tiempo_total = obtener_tiempo() - tiempo_inicio;
    
    printf("\n=== Simulación Completada ===\n");
    printf("Tiempo total: %.3f segundos\n", tiempo_total);
    
    liberar_grilla(grilla);
    return 0;
}
