#ifndef UTILIDADES_H
#define UTILIDADES_H

#include <time.h>

// Devolver número aleatorio en [0, 1)
double rand_double(void);

// Medir tiempo en segundos (alta precisión)
double get_time(void);

// Crear directorio recursivamente
int crear_directorio(const char *path);

#endif // UTILIDADES_H
