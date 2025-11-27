#ifndef SIR_H
#define SIR_H

typedef struct {
    double beta;
    double gamma;
    int N;
    int grid_size;
    int dias;
    double dt;
} ParametrosSIR;

typedef struct {
    int **S;
    int **I;
    int **R;
    int size;
} GrillaSIR;

GrillaSIR* crear_grilla(int size);
void liberar_grilla(GrillaSIR* grilla);
void inicializar_grilla(GrillaSIR* grilla, int infectados_iniciales);
void simular_dia(GrillaSIR* grilla, ParametrosSIR params, int dia);
void calcular_estadisticas(GrillaSIR* grilla, int* total_S, int* total_I, int* total_R);
void guardar_snapshot(GrillaSIR* grilla, int dia, const char* carpeta);

#endif
