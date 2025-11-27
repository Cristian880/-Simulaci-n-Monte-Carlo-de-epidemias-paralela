#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <time.h>

FILE* abrir_archivo(const char* nombre, const char* modo);
void crear_directorio(const char* nombre);
double obtener_tiempo();
void imprimir_progreso(int dia, int total_dias);
void inicializar_random(unsigned int seed);
int random_int(int min, int max);
double random_double();

#endif
