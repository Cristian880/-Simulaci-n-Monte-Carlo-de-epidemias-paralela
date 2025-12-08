#ifndef SIMULACION_H
#define SIMULACION_H

#include <stdint.h>

#define N 1000
#define DIAS 365

typedef enum {
    SUSCEPTIBLE = 0,
    INFECTADO = 1,
    RECUPERADO = 2,
    MUERTO = 3
} Estado;

typedef struct {
    int S, I, R, D;
    int nuevos_infectados;
    double R0_efectivo;
} Estadisticas;

// Inicializar población con infectados aleatorios
void inicializar_poblacion(uint8_t *grilla, int infectados_iniciales);

// Simular un día completo
void simular_dia(uint8_t *grilla_actual, uint8_t *grilla_nueva, 
                 Estadisticas *stats);

// Contar infectados en la vecindad de Moore de (i, j)
int contar_infectados_vecinos(uint8_t *grilla, int i, int j);

// Exportar snapshot de la grilla a CSV
void exportar_snapshot(uint8_t *grilla, int dia, const char *dir);

// Exportar estadísticas diarias a CSV
void exportar_estadisticas(Estadisticas *stats_array, int dias, 
                          const char *archivo);

#endif // SIMULACION_H
