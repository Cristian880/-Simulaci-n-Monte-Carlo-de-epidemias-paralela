#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <omp.h>

// Parámetros del caso pequeño
#define N_PEQUENO 10
#define DIAS_PEQUENO 50
#define BETA 0.3
#define GAMMA 0.1
#define MU 0.02

typedef enum {
    SUSCEPTIBLE = 0,
    INFECTADO = 1,
    RECUPERADO = 2,
    MUERTO = 3
} Estado;

typedef struct {
    int S, I, R, D;
} Estadisticas;

double rand_double(void) {
    return (double)rand() / RAND_MAX;
}

void inicializar_poblacion_pequena(uint8_t *grilla, int infectados) {
    for (int i = 0; i < N_PEQUENO * N_PEQUENO; i++) {
        grilla[i] = SUSCEPTIBLE;
    }
    for (int k = 0; k < infectados; k++) {
        int pos = rand() % (N_PEQUENO * N_PEQUENO);
        grilla[pos] = INFECTADO;
    }
}

int contar_infectados_vecinos_pequeno(uint8_t *grilla, int i, int j) {
    int count = 0;
    for (int di = -1; di <= 1; di++) {
        for (int dj = -1; dj <= 1; dj++) {
            if (di == 0 && dj == 0) continue;
            int ni = (i + di + N_PEQUENO) % N_PEQUENO;
            int nj = (j + dj + N_PEQUENO) % N_PEQUENO;
            if (grilla[ni * N_PEQUENO + nj] == INFECTADO) count++;
        }
    }
    return count;
}

// Versión secuencial
void simular_dia_secuencial(uint8_t *grilla_actual, uint8_t *grilla_nueva, 
                            Estadisticas *stats) {
    for (int i = 0; i < N_PEQUENO * N_PEQUENO; i++) {
        grilla_nueva[i] = grilla_actual[i];
    }
    
    int I_anterior = 0;
    for (int i = 0; i < N_PEQUENO * N_PEQUENO; i++) {
        if (grilla_actual[i] == INFECTADO) I_anterior++;
    }
    
    for (int i = 0; i < N_PEQUENO; i++) {
        for (int j = 0; j < N_PEQUENO; j++) {
            int idx = i * N_PEQUENO + j;
            Estado estado = grilla_actual[idx];
            
            if (estado == SUSCEPTIBLE) {
                int infectados_vecinos = contar_infectados_vecinos_pequeno(grilla_actual, i, j);
                if (infectados_vecinos > 0) {
                    double prob_infectarse = 1.0 - pow(1.0 - BETA, infectados_vecinos);
                    if (rand_double() < prob_infectarse) {
                        grilla_nueva[idx] = INFECTADO;
                    }
                }
            }
            else if (estado == INFECTADO) {
                double rv = rand_double();
                if (rv < MU) grilla_nueva[idx] = MUERTO;
                else if (rv < MU + GAMMA) grilla_nueva[idx] = RECUPERADO;
            }
        }
    }
    
    stats->S = 0; stats->I = 0; stats->R = 0; stats->D = 0;
    for (int i = 0; i < N_PEQUENO * N_PEQUENO; i++) {
        if (grilla_nueva[i] == SUSCEPTIBLE) stats->S++;
        else if (grilla_nueva[i] == INFECTADO) stats->I++;
        else if (grilla_nueva[i] == RECUPERADO) stats->R++;
        else if (grilla_nueva[i] == MUERTO) stats->D++;
    }
}

// Versión paralela
void simular_dia_paralelo(uint8_t *grilla_actual, uint8_t *grilla_nueva, 
                          Estadisticas *stats) {
    #pragma omp parallel for collapse(2)
    for (int i = 0; i < N_PEQUENO; i++) {
        for (int j = 0; j < N_PEQUENO; j++) {
            grilla_nueva[i * N_PEQUENO + j] = grilla_actual[i * N_PEQUENO + j];
        }
    }
    
    int I_anterior = 0;
    #pragma omp parallel for reduction(+:I_anterior)
    for (int i = 0; i < N_PEQUENO * N_PEQUENO; i++) {
        if (grilla_actual[i] == INFECTADO) I_anterior++;
    }
    
    #pragma omp parallel for collapse(2) schedule(static, 1)
    for (int i = 0; i < N_PEQUENO; i++) {
        for (int j = 0; j < N_PEQUENO; j++) {
            int idx = i * N_PEQUENO + j;
            Estado estado = grilla_actual[idx];
            
            if (estado == SUSCEPTIBLE) {
                int infectados_vecinos = contar_infectados_vecinos_pequeno(grilla_actual, i, j);
                if (infectados_vecinos > 0) {
                    double prob_infectarse = 1.0 - pow(1.0 - BETA, infectados_vecinos);
                    if (rand_double() < prob_infectarse) {
                        grilla_nueva[idx] = INFECTADO;
                    }
                }
            }
            else if (estado == INFECTADO) {
                double rv = rand_double();
                if (rv < MU) grilla_nueva[idx] = MUERTO;
                else if (rv < MU + GAMMA) grilla_nueva[idx] = RECUPERADO;
            }
        }
    }
    
    stats->S = 0; stats->I = 0; stats->R = 0; stats->D = 0;
    #pragma omp parallel for reduction(+:stats->S, stats->I, stats->R, stats->D)
    for (int i = 0; i < N_PEQUENO * N_PEQUENO; i++) {
        if (grilla_nueva[i] == SUSCEPTIBLE) stats->S++;
        else if (grilla_nueva[i] == INFECTADO) stats->I++;
        else if (grilla_nueva[i] == RECUPERADO) stats->R++;
        else if (grilla_nueva[i] == MUERTO) stats->D++;
    }
}

int main(void) {
    printf("========================================\n");
    printf("  VALIDACIÓN: Caso Pequeño 10x10, 50 días\n");
    printf("========================================\n\n");
    
    // Caso secuencial
    printf("Ejecutando versión SECUENCIAL...\n");
    srand(42);
    uint8_t *grid_seq_actual = (uint8_t *)malloc(N_PEQUENO * N_PEQUENO);
    uint8_t *grid_seq_nueva = (uint8_t *)malloc(N_PEQUENO * N_PEQUENO);
    Estadisticas *stats_seq = (Estadisticas *)malloc(DIAS_PEQUENO * sizeof(Estadisticas));
    
    inicializar_poblacion_pequena(grid_seq_actual, 2);
    
    for (int dia = 0; dia < DIAS_PEQUENO; dia++) {
        simular_dia_secuencial(grid_seq_actual, grid_seq_nueva, &stats_seq[dia]);
        uint8_t *temp = grid_seq_actual;
        grid_seq_actual = grid_seq_nueva;
        grid_seq_nueva = temp;
    }
    
    // Caso paralelo
    printf("Ejecutando versión PARALELA...\n");
    srand(42);
    uint8_t *grid_par_actual = (uint8_t *)malloc(N_PEQUENO * N_PEQUENO);
    uint8_t *grid_par_nueva = (uint8_t *)malloc(N_PEQUENO * N_PEQUENO);
    Estadisticas *stats_par = (Estadisticas *)malloc(DIAS_PEQUENO * sizeof(Estadisticas));
    
    inicializar_poblacion_pequena(grid_par_actual, 2);
    
    for (int dia = 0; dia < DIAS_PEQUENO; dia++) {
        simular_dia_paralelo(grid_par_actual, grid_par_nueva, &stats_par[dia]);
        uint8_t *temp = grid_par_actual;
        grid_par_actual = grid_par_nueva;
        grid_par_nueva = temp;
    }
    
    // Comparar resultados
    printf("\nCOMPARACIÓN DE RESULTADOS:\n");
    printf("%-10s %-15s %-15s %-10s\n", "Día", "Secuencial(I)", "Paralelo(I)", "Diferencia");
    printf("%-10s %-15s %-15s %-10s\n", "---", "------", "------", "----------");
    
    int max_diff = 0;
    int dias_diferentes = 0;
    
    for (int i = 0; i < DIAS_PEQUENO; i++) {
        int diff = abs(stats_seq[i].I - stats_par[i].I);
        if (diff > 0) dias_diferentes++;
        if (diff > max_diff) max_diff = diff;
        
        if (i % 5 == 0 || i == DIAS_PEQUENO - 1) {
            printf("%-10d %-15d %-15d %-10d\n", i, stats_seq[i].I, stats_par[i].I, diff);
        }
    }
    
    printf("\n========================================\n");
    printf("  RESULTADO FINAL\n");
    printf("========================================\n");
    printf("Días con diferencia: %d/%d\n", dias_diferentes, DIAS_PEQUENO);
    printf("Diferencia máxima:   %d infectados\n", max_diff);
    
    if (max_diff == 0) {
        printf("\n✓ VALIDACIÓN EXITOSA: Ambas versiones son idénticas.\n");
        printf("✓ Secuencial y paralelo producen el MISMO resultado.\n");
        free(grid_seq_actual); free(grid_seq_nueva); free(stats_seq);
        free(grid_par_actual); free(grid_par_nueva); free(stats_par);
        return 0;
    } else {
        printf("\n✗ VALIDACIÓN FALLIDA: Diferencias detectadas.\n");
        free(grid_seq_actual); free(grid_seq_nueva); free(stats_seq);
        free(grid_par_actual); free(grid_par_nueva); free(stats_par);
        return 1;
    }
}
