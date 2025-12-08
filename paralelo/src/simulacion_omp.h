#ifndef SIMULACION_OMP_H
#define SIMULACION_OMP_H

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

void inicializar_poblacion(uint8_t *grilla, int infectados_iniciales);
void simular_dia_omp(uint8_t *grilla_actual, uint8_t *grilla_nueva, 
                     Estadisticas *stats);
int contar_infectados_vecinos(uint8_t *grilla, int i, int j);
void exportar_snapshot(uint8_t *grilla, int dia, const char *dir);
void exportar_estadisticas(Estadisticas *stats_array, int dias, 
                          const char *archivo);

#endif // SIMULACION_OMP_H