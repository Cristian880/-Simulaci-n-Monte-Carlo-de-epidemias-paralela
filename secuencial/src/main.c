#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "simulacion.h"
#include "utilidades.h"

int main(int argc, char *argv[]) {
    printf("========================================\n");
    printf("  Simulación SIR Secuencial\n");
    printf("  Grilla: %d x %d = %d celdas\n", N, N, N*N);
    printf("  Duración: %d días\n", DIAS);
    printf("========================================\n\n");
    
    // Inicializar semilla aleatoria
    srand(42);
    
    // Asignar memoria
    size_t grid_size = N * N * sizeof(uint8_t);
    uint8_t *grilla_actual = (uint8_t *)malloc(grid_size);
    uint8_t *grilla_nueva = (uint8_t *)malloc(grid_size);
    Estadisticas *stats = (Estadisticas *)malloc(DIAS * sizeof(Estadisticas));
    
    if (!grilla_actual || !grilla_nueva || !stats) {
        fprintf(stderr, "Error: no hay memoria suficiente\n");
        return 1;
    }
    
    // Crear directorio de salida
    crear_directorio("datos");
    crear_directorio("datos/snapshots");
    crear_directorio("datos/snapshots/secuencial");
    
    // Inicializar población
    printf("Inicializando población...\n");
    inicializar_poblacion(grilla_actual, 100);
    
    // Exportar estado inicial
    exportar_snapshot(grilla_actual, 0, "datos/snapshots/secuencial");
    
    // Calcular estadísticas iniciales
    int I_init = 0;
    for (int i = 0; i < N*N; i++) {
        if (grilla_actual[i] == INFECTADO) I_init++;
    }
    stats[0].S = N*N - I_init;
    stats[0].I = I_init;
    stats[0].R = 0;
    stats[0].D = 0;
    stats[0].nuevos_infectados = I_init;
    stats[0].R0_efectivo = 1.0;
    
    // Medir tiempo de simulación
    double t_inicio = get_time();
    
    // Simulación
    printf("Ejecutando simulación... (0%%)\r");
    fflush(stdout);
    
    for (int dia = 1; dia < DIAS; dia++) {
        simular_dia(grilla_actual, grilla_nueva, &stats[dia]);
        
        // Intercambiar buffers
        uint8_t *temp = grilla_actual;
        grilla_actual = grilla_nueva;
        grilla_nueva = temp;
        
        // Guardar snapshot cada 7 días
        if (dia % 7 == 0) {
            exportar_snapshot(grilla_actual, dia, "datos/snapshots/secuencial");
        }
        
        // Progreso
        if (dia % 30 == 0) {
            printf("Ejecutando simulación... (%d%%)\r", (dia * 100) / DIAS);
            fflush(stdout);
        }
    }
    
    double t_fin = get_time();
    double tiempo_total = t_fin - t_inicio;
    
    printf("Ejecutando simulación... (100%%)\n");
    
    // Exportar estadísticas
    printf("Exportando resultados...\n");
    exportar_estadisticas(stats, DIAS, "datos/estadisticas_seq.csv");
    
    // Estadísticas finales
    printf("\n========================================\n");
    printf("  RESULTADOS FINALES\n");
    printf("========================================\n");
    printf("Tiempo total:        %.3f segundos\n", tiempo_total);
    printf("Susceptibles:        %d\n", stats[DIAS-1].S);
    printf("Infectados:          %d\n", stats[DIAS-1].I);
    printf("Recuperados:         %d\n", stats[DIAS-1].R);
    printf("Muertos:             %d\n", stats[DIAS-1].D);
    
    // Buscar pico máximo
    int max_infectados = 0;
    int dia_pico = 0;
    for (int i = 0; i < DIAS; i++) {
        if (stats[i].I > max_infectados) {
            max_infectados = stats[i].I;
            dia_pico = i;
        }
    }
    printf("Pico máximo:         %d infectados (día %d)\n", max_infectados, dia_pico);
    printf("========================================\n\n");
    
    // Liberar memoria
    free(grilla_actual);
    free(grilla_nueva);
    free(stats);
    
    return 0;
}
