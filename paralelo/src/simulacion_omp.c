#include "simulacion_omp.h"
#include "utilidades.h"
#include <stdlib.h>
#include <stdint.h>      // ✅ Para uint8_t
#include <stdio.h>
#include <math.h>
#include <time.h>        // ✅ Para time()
#include <omp.h>

#define BETA 0.3
#define GAMMA 0.1
#define MU 0.02

void inicializar_poblacion(uint8_t *grilla, int infectados_iniciales) {
    // Inicializar todos como susceptibles
    for (int i = 0; i < N * N; i++) {
        grilla[i] = SUSCEPTIBLE;
    }
    
    // Asignar infectados aleatorios
    for (int k = 0; k < infectados_iniciales; k++) {
        int pos = rand() % (N * N);
        grilla[pos] = INFECTADO;
    }
}

int contar_infectados_vecinos(uint8_t *grilla, int i, int j) {
    int count = 0;
    
    // Vecindad de Moore (8 vecinos con condiciones periódicas)
    for (int di = -1; di <= 1; di++) {
        for (int dj = -1; dj <= 1; dj++) {
            if (di == 0 && dj == 0) continue;
            
            int ni = (i + di + N) % N;
            int nj = (j + dj + N) % N;
            
            int idx = ni * N + nj;
            if (grilla[idx] == INFECTADO) {
                count++;
            }
        }
    }
    
    return count;
}

void simular_dia_omp(uint8_t *grilla_actual, uint8_t *grilla_nueva, 
                     Estadisticas *stats) {
    // Copiar grilla actual a nueva
    #pragma omp parallel for collapse(2)
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            grilla_nueva[i * N + j] = grilla_actual[i * N + j];
        }
    }
    
    // Contar infectados anteriores
    int I_anterior = 0;
    #pragma omp parallel for reduction(+:I_anterior)
    for (int i = 0; i < N * N; i++) {
        if (grilla_actual[i] == INFECTADO) I_anterior++;
    }
    
    // ✅ CORRECCIÓN: Cada thread tiene su propia semilla
    #pragma omp parallel
    {
        unsigned int seed = omp_get_thread_num() * 12345 + time(NULL);
        
        #pragma omp for collapse(2) schedule(static)
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                int idx = i * N + j;
                Estado estado_actual = grilla_actual[idx];
                
                if (estado_actual == SUSCEPTIBLE) {
                    int infectados_vecinos = contar_infectados_vecinos(grilla_actual, i, j);
                    
                    if (infectados_vecinos > 0) {
                        double prob_no_infectarse = pow(1.0 - BETA, infectados_vecinos);
                        double prob_infectarse = 1.0 - prob_no_infectarse;
                        
                        if (rand_double_r(&seed) < prob_infectarse) {
                            grilla_nueva[idx] = INFECTADO;
                        }
                    }
                }
                else if (estado_actual == INFECTADO) {
                    double rand_val = rand_double_r(&seed);
                    
                    if (rand_val < MU) {
                        grilla_nueva[idx] = MUERTO;
                    }
                    else if (rand_val < MU + GAMMA) {
                        grilla_nueva[idx] = RECUPERADO;
                    }
                }
            }
        }
    }
    
    // Contar estadísticas
    stats->S = 0;
    stats->I = 0;
    stats->R = 0;
    stats->D = 0;
    
    #pragma omp parallel for reduction(+:stats->S, stats->I, stats->R, stats->D)
    for (int i = 0; i < N * N; i++) {
        if (grilla_nueva[i] == SUSCEPTIBLE) stats->S++;
        else if (grilla_nueva[i] == INFECTADO) stats->I++;
        else if (grilla_nueva[i] == RECUPERADO) stats->R++;
        else if (grilla_nueva[i] == MUERTO) stats->D++;
    }
    
    stats->nuevos_infectados = stats->I - I_anterior;
    if (stats->nuevos_infectados < 0) stats->nuevos_infectados = 0;
    
    stats->R0_efectivo = (I_anterior > 0) ? (double)stats->I / I_anterior : 0.0;
}

void exportar_snapshot(uint8_t *grilla, int dia, const char *dir) {
    char filename[256];
    snprintf(filename, sizeof(filename), "%s/snapshot_dia_%03d.csv", dir, dia);
    
    FILE *f = fopen(filename, "w");
    if (!f) {
        fprintf(stderr, "Error: no se puede abrir %s\n", filename);
        return;
    }
    
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            fprintf(f, "%d", grilla[i * N + j]);
            if (j < N - 1) fprintf(f, ",");
        }
        fprintf(f, "\n");
    }
    
    fclose(f);
}

void exportar_estadisticas(Estadisticas *stats_array, int dias, 
                          const char *archivo) {
    FILE *f = fopen(archivo, "w");
    if (!f) {
        fprintf(stderr, "Error: no se puede abrir %s\n", archivo);
        return;
    }
    
    fprintf(f, "dia,S,I,R,D,nuevos_infectados,R0_efectivo\n");
    
    for (int i = 0; i < dias; i++) {
        fprintf(f, "%d,%d,%d,%d,%d,%d,%.4f\n",
                i,
                stats_array[i].S,
                stats_array[i].I,
                stats_array[i].R,
                stats_array[i].D,
                stats_array[i].nuevos_infectados,
                stats_array[i].R0_efectivo);
    }
    
    fclose(f);
}