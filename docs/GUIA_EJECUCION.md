# Guía de Ejecución - Proyecto SIR Paralelo

## Secuencia Recomendada

### 1. Compilar todo

\`\`\`bash
cd experimentos/scripts
bash compilar_todo.sh
cd ../..
\`\`\`

### 2. Ejecutar validación (IMPORTANTE)

Verificar que ambas versiones producen resultados idénticos:

\`\`\`bash
./validacion/bin/validar
\`\`\`

Salida esperada:
\`\`\`
========================================
  VALIDACIÓN: Caso Pequeño 10x10, 50 días
========================================
...
========================================
  RESULTADO FINAL
========================================
Días con diferencia: 0/50
Diferencia máxima:   0 infectados

✓ VALIDACIÓN EXITOSA: Ambas versiones son idénticas.
\`\`\`

### 3. Ejecutar versión secuencial

\`\`\`bash
./secuencial/bin/sir_seq
\`\`\`

Genera:
- `datos/estadisticas_seq.csv`: Estadísticas diarias
- `datos/snapshots/secuencial/`: Snapshots cada 7 días

Tiempo esperado: 30-60 segundos

### 4. Ejecutar versión paralela

\`\`\`bash
# Con número de threads específico (ejemplo: 4)
export OMP_NUM_THREADS=4
./paralelo/bin/sir_omp

# Dejar que OpenMP elija automáticamente
./paralelo/bin/sir_omp
\`\`\`

Genera:
- `datos/estadisticas_omp.csv`: Estadísticas diarias
- `datos/snapshots/paralelo/`: Snapshots cada 7 días

### 5. Experimentos de Strong Scaling

Ejecutar automáticamente con 1, 2, 4, 8 threads (5 repeticiones cada uno):

\`\`\`bash
cd experimentos/scripts
bash run_scaling.sh
cd ../..
\`\`\`

Genera:
- `datos/tiempos_scaling.csv`: Tiempos brutos por repetición
- `datos/estadisticas_scaling.csv`: Estadísticas consolidadas

Tiempo total: ~10-20 minutos (depende de hardware)

### 6. Generar visualizaciones

\`\`\`bash
cd visualizacion

# Instalar dependencias Python
pip3 install -r requirements.txt

# Generar animaciones (GIF)
python3 generar_animacion.py

# Generar gráficas de speed-up
python3 graficar_speedup.py

# Generar gráficas de métricas SIR
python3 graficar_metricas_sir.py

cd ..
\`\`\`

Genera en `visualizacion/output/`:
- `animacion_secuencial.gif`: Evolución de estados (versión secuencial)
- `animacion_paralelo.gif`: Evolución de estados (versión paralela)
- `animacion_comparacion.gif`: Lado a lado (secuencial vs paralelo)
- `speedup.png`: Gráfica de speed-up y eficiencia
- `metricas_sir.png`: Gráficas de dinámica epidémica (S, I, R, D)

## Ejecutar TODO en Automatizado

Crear script `run_all.sh`:

\`\`\`bash
#!/bin/bash
set -e

echo "1. Compilando..."
cd experimentos/scripts && bash compilar_todo.sh && cd ../..

echo "2. Validando..."
./validacion/bin/validar

echo "3. Ejecutando simulaciones..."
./secuencial/bin/sir_seq
export OMP_NUM_THREADS=4 && ./paralelo/bin/sir_omp

echo "4. Experimentos de scaling..."
cd experimentos/scripts && bash run_scaling.sh && cd ../..

echo "5. Visualizaciones..."
cd visualizacion && python3 generar_animacion.py && python3 graficar_speedup.py && python3 graficar_metricas_sir.py && cd ..

echo "✓ TODO COMPLETADO"
\`\`\`

\`\`\`bash
chmod +x run_all.sh
./run_all.sh
\`\`\`

## Controlar Número de Threads

\`\`\`bash
# Ver número máximo de threads disponibles
echo "Threads disponibles: $OMP_NUM_THREADS"

# Ejecutar con número específico
export OMP_NUM_THREADS=2
./paralelo/bin/sir_omp

export OMP_NUM_THREADS=4
./paralelo/bin/sir_omp

export OMP_NUM_THREADS=8
./paralelo/bin/sir_omp

# Ver uso actual de threads
OMP_NUM_THREADS=4 ./paralelo/bin/sir_omp &
top -H -p $(pgrep -o sir_omp)
\`\`\`

## Salida de Programas

### Versión Secuencial/Paralela

\`\`\`
========================================
  Simulación SIR Secuencial
  Grilla: 1000 x 1000 = 1000000 celdas
  Duración: 365 días
========================================

Inicializando población...
Ejecutando simulación... (0%)
Ejecutando simulación... (50%)
Ejecutando simulación... (100%)
Exportando resultados...

========================================
  RESULTADOS FINALES
========================================
Tiempo total:        45.234 segundos
Susceptibles:        290451
Infectados:          315
Recuperados:         703821
Muertos:             5413
Pico máximo:         150782 infectados (día 48)
========================================
\`\`\`

### Validación

\`\`\`
✓ VALIDACIÓN EXITOSA: Ambas versiones son idénticas.
\`\`\`

## Archivos Generados

Después de ejecutar todo, la estructura será:

\`\`\`
datos/
├── estadisticas_seq.csv           # Datos secuencial
├── estadisticas_omp.csv           # Datos paralelo
├── tiempos_scaling.csv            # Tiempos brutos
├── estadisticas_scaling.csv       # Estadísticas consolidadas
└── snapshots/
    ├── secuencial/
    │   ├── snapshot_dia_000.csv
    │   ├── snapshot_dia_007.csv
    │   └── ...
    └── paralelo/
        ├── snapshot_dia_000.csv
        └── ...

visualizacion/output/
├── animacion_secuencial.gif
├── animacion_paralelo.gif
├── animacion_comparacion.gif
├── speedup.png
└── metricas_sir.png
\`\`\`
