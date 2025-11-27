# Simulación Paralela del Modelo SIR Epidemiológico

Proyecto de simulación del modelo SIR con paralelización usando OpenMP.

## Requisitos
- GCC con soporte OpenMP
- Python 3.7+
- make

## Compilación
```bash
cd secuencial
make
```

## Ejecución
```bash
./bin/sir_seq
```

## Estructura
- `secuencial/` - Versión sin paralelizar
- `paralelo/` - Versión con OpenMP
- `datos/` - Resultados de simulaciones
- `visualizacion/` - Scripts Python para gráficas
