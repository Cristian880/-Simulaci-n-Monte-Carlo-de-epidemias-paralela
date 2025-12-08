#include "utilidades.h"
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>

double rand_double_r(unsigned int *seed) {
    return (double)rand_r(seed) / RAND_MAX;
}

double get_time(void) {
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

int crear_directorio(const char *path) {
    return mkdir(path, 0755);
}