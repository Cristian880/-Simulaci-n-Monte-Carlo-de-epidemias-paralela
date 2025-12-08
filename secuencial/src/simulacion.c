#include "simulacion.h"
#include "utilidades.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

// Parámetros epidemiológicos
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
            if (di == 0 && dj == 0) continue;  // No contar a sí mismo
            
            int ni = (i + di + N) % N;  // Condición periódica en i
            int nj = (j + dj + N) % N;  // Condición periódica en j
            
            int idx = ni * N + nj;
            if (grilla[idx] == INFECTADO) {
                count++;
            }
        }
    }
    
    return count;
}

void simular_dia(uint8_t *grilla_actual, uint8_t *grilla_nueva, 
                 Estadisticas *stats) {
    // Copiar grilla actual a nueva
    for (int i = 0; i < N * N; i++) {
        grilla_nueva[i] = grilla_actual[i];
    }
    
    // Contar estadísticas iniciales
    int I_anterior = 0;
    for (int i = 0; i < N * N; i++) {
        if (grilla_actual[i] == INFECTADO) I_anterior++;
    }
    
    // Actualizar cada celda
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int idx = i * N + j;
            Estado estado_actual = grilla_actual[idx];
            
            if (estado_actual == SUSCEPTIBLE) {
                // Contar infectados en la vecindad
                int infectados_vecinos = contar_infectados_vecinos(grilla_actual, i, j);
                
                if (infectados_vecinos > 0) {
                    // Probabilidad de infectarse: 1 - (1-β)^N_I
                    double prob_no_infectarse = pow(1.0 - BETA, infectados_vecinos);
                    double prob_infectarse = 1.0 - prob_no_infectarse;
                    
                    if (rand_double() < prob_infectarse) {
                        grilla_nueva[idx] = INFECTADO;
                    }
                }
            }
            else if (estado_actual == INFECTADO) {
                // Decidir si muere, se recupera o sigue infectado
                double rand_val = rand_double();
                
                if (rand_val < MU) {
                    // Muere
                    grilla_nueva[idx] = MUERTO;
                }
                else if (rand_val < MU + GAMMA) {
                    // Se recupera
                    grilla_nueva[idx] = RECUPERADO;
                }
                // Si no, permanece INFECTADO
            }
            // RECUPERADO y MUERTO permanecen en ese estado
        }
    }
    
    // Calcular estadísticas finales
    stats->S = 0;
    stats->I = 0;
    stats->R = 0;
    stats->D = 0;
    stats->nuevos_infectados = 0;
    
    for (int i = 0; i < N * N; i++) {
        if (grilla_nueva[i] == SUSCEPTIBLE) stats->S++;
        else if (grilla_nueva[i] == INFECTADO) stats->I++;
        else if (grilla_nueva[i] == RECUPERADO) stats->R++;
        else if (grilla_nueva[i] == MUERTO) stats->D++;
    }
    
    // Nuevos infectados = diferencia con día anterior
    stats->nuevos_infectados = stats->I - I_anterior;
    if (stats->nuevos_infectados < 0) stats->nuevos_infectados = 0;
    
    // R0 efectivo (estimado como ratio de infectados día actual vs anterior)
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
    
    // Escribir como matriz CSV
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
    
    // Encabezado
    fprintf(f, "dia,S,I,R,D,nuevos_infectados,R0_efectivo\n");
    
    // Datos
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
