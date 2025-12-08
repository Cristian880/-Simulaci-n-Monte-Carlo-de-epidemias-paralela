# Simulación Paralela del Modelo SIR Epidemiológico

Implementación completa en C con OpenMP de un modelo SIR (Susceptible-Infectado-Recuperado) para simular la propagación de enfermedades en una grilla 2D de 1000×1000 celdas durante 365 días.

## Características

- **Versión Secuencial**: Implementación base del algoritmo SIR en C puro
- **Versión Paralela**: Optimizada con OpenMP para múltiples cores (1, 2, 4, 8)
- **Validación Automática**: Caso pequeño (10×10, 50 días) con comparador binario
- **Experimentos de Scaling**: Medición automática de speed-up y eficiencia
- **Visualizaciones**: Animaciones GIF y gráficas de resultados con Python
- **Informe Completo**: Documentación del modelo, implementación y resultados

## Requisitos

### Sistema
- GCC 9.0+ con soporte para OpenMP
- Make
- Python 3.7+

### Librerías necesarias

\`\`\`bash
# Linux (Debian/Ubuntu)
sudo apt-get install build-essential libomp-dev

# Python
pip install numpy matplotlib imageio pandas scipy
\`\`\`

## Compilación

\`\`\`bash
# Compilar versión secuencial
cd secuencial && make && cd ..

# Compilar versión paralela
cd paralelo && make && cd ..

# Compilar herramientas de validación
cd validacion && make && cd ..
\`\`\`

## Ejecución

### Simular versión secuencial (365 días, 1000×1000 celdas)
\`\`\`bash
./secuencial/bin/sir_seq
\`\`\`

Genera:
- `datos/snapshots/secuencial/*.csv`: Estado de la grilla cada 7 días
- `datos/estadisticas_seq.csv`: Estadísticas diarias (S, I, R, D)

### Simular versión paralela
\`\`\`bash
export OMP_NUM_THREADS=4
./paralelo/bin/sir_omp
\`\`\`

### Validación (caso pequeño: 10×10, 50 días)
\`\`\`bash
cd validacion
make
./bin/validar
cd ..
\`\`\`

Compara automáticamente que secuencial y paralelo produzcan idénticos resultados.

### Experimentos de Strong Scaling
\`\`\`bash
cd experimentos/scripts
chmod +x run_scaling.sh
./run_scaling.sh
cd ../..
\`\`\`

Ejecuta la versión paralela con 1, 2, 4, 8 threads, 5 repeticiones cada uno.
Genera: `experimentos/resultados/tiempos_scaling.csv`

### Generar visualizaciones
\`\`\`bash
cd visualizacion
pip install -r requirements.txt
python generar_animacion.py              # GIF de la simulación
python graficar_speedup.py               # Gráfica de speed-up
python graficar_metricas_sir.py          # Gráficas S, I, R, D vs tiempo
cd ..
\`\`\`

Genera en `visualizacion/output/`:
- `animacion_secuencial.gif`: Evolución de estados en la grilla
- `speedup.png`: Gráfica de speed-up vs número de threads
- `metricas_sir.png`: Gráficas de poblaciones (S, I, R, D) en tiempo

## Estructura de Archivos

\`\`\`
proyecto-sir-paralelo/
├── README.md
├── .gitignore
├── secuencial/              # Versión secuencial
│   ├── src/
│   │   ├── main.c
│   │   ├── simulacion.c
│   │   ├── simulacion.h
│   │   ├── utilidades.c
│   │   └── utilidades.h
│   ├── Makefile
│   └── bin/
├── paralelo/                # Versión paralela con OpenMP
│   ├── src/
│   │   ├── main.c
│   │   ├── simulacion_omp.c
│   │   ├── simulacion_omp.h
│   │   ├── utilidades.c
│   │   └── utilidades.h
│   ├── Makefile
│   └── bin/
├── validacion/              # Herramientas de validación
│   ├── validar.c
│   ├── Makefile
│   └── bin/
├── experimentos/
│   ├── scripts/
│   │   ├── run_scaling.sh
│   │   ├── compilar_todo.sh
│   │   └── limpiar.sh
│   └── resultados/
├── visualizacion/
│   ├── generar_animacion.py
│   ├── graficar_speedup.py
│   ├── graficar_metricas_sir.py
│   ├── requirements.txt
│   └── output/
├── datos/
│   ├── parametros.config
│   └── snapshots/
└── informe/
    └── plantilla_informe.md
\`\`\`

## Parámetros del Modelo

Editables en `datos/parametros.config`:
- `N = 1000`: Tamaño de grilla (1000×1000 = 1 millón de celdas)
- `DIAS = 365`: Duración de la simulación
- `BETA = 0.3`: Probabilidad de contagio
- `GAMMA = 0.1`: Probabilidad de recuperación
- `MU = 0.02`: Probabilidad de muerte
- `INFECTADOS_INICIALES = 100`: Población inicial infectada

## Análisis Esperado

Para una grilla de 1000×1000 con 365 días:
- **Tiempo secuencial**: ~30-60 segundos
- **Speed-up paralelo (8 cores)**: 5-7x (overhead de sincronización)
- **Pico máximo de infectados**: Típicamente en días 40-60
- **Población total final**: ~1% muertos + 60-70% recuperados

## Troubleshooting

### OpenMP no funciona
\`\`\`bash
gcc -fopenmp -xc -o /dev/null - <<< "int main(){return 0;}"
\`\`\`
Si falla, instalar: `sudo apt-get install libomp-dev`

### Archivo de configuración no encontrado
El programa busca `datos/parametros.config`. Crear directorio manualmente:
\`\`\`bash
mkdir -p datos
\`\`\`

### Python: módulo no encontrado
\`\`\`bash
pip install --upgrade pip
pip install -r visualizacion/requirements.txt
\`\`\`

## Licencia

Proyecto educativo para demostración de paralelización con OpenMP.

## Autor

Generado automáticamente con especificaciones SIR epidemiológicas completas.
\`\`\`

```config file="datos/parametros.config"
# Parámetros del Modelo SIR Epidemiológico
# ==========================================

# Dimensiones
TAMAÑO_GRILLA=1000
DIAS_SIMULACION=365

# Parámetros epidemiológicos
BETA=0.3
GAMMA=0.1
MU=0.02

# Condiciones iniciales
INFECTADOS_INICIALES=100
SEMILLA_ALEATORIA=42

# Configuración de salida
SNAPSHOT_CADA_N_DIAS=7
SALIDA_SNAPSHOTS=datos/snapshots/
SALIDA_ESTADISTICAS=datos/estadisticas.csv
