#!/bin/bash

# Script para ejecutar experimentos de strong scaling
set -e

OUTPUT_DIR="../../datos"
mkdir -p "$OUTPUT_DIR"
RESULTADOS="$OUTPUT_DIR/tiempos_scaling.csv"

echo "=========================================="
echo "  Experimentos de Strong Scaling"
echo "=========================================="
echo ""

# Crear archivo CSV de resultados
echo "threads,repeticion,tiempo_segundos" > "$RESULTADOS"

# Configuración de threads a probar
THREADS_LIST=(1 2 4 8)
REPETICIONES=5

echo "Compilando versión paralela..."
cd ../../paralelo
make clean > /dev/null 2>&1
make > /dev/null 2>&1
EXEC="$(pwd)/bin/sir_omp"
cd ../../experimentos/scripts

echo "Ejecutando experimentos..."
echo ""

TOTAL_EXPERIMENTOS=$((${#THREADS_LIST[@]} * REPETICIONES))
EXPERIMENTO_ACTUAL=0

for threads in "${THREADS_LIST[@]}"; do
    echo "Threads = $threads:"
    
    for rep in $(seq 1 $REPETICIONES); do
        EXPERIMENTO_ACTUAL=$((EXPERIMENTO_ACTUAL + 1))
        PORCENTAJE=$(((EXPERIMENTO_ACTUAL * 100) / TOTAL_EXPERIMENTOS))
        
        # Ejecutar con N threads
        export OMP_NUM_THREADS=$threads
        
        # Medir tiempo con /usr/bin/time
        TIEMPO=$( ( { time $EXEC > /dev/null 2>&1; } 2>&1 | grep real | awk '{print $2}') )
        
        # Convertir tiempo (mm:ss.ms) a segundos
        if [[ $TIEMPO == *":"* ]]; then
            MINUTOS=$(echo $TIEMPO | cut -d: -f1)
            SEGUNDOS=$(echo $TIEMPO | cut -d: -f2)
            TIEMPO_SEG=$(echo "$MINUTOS * 60 + $SEGUNDOS" | bc)
        else
            TIEMPO_SEG=$TIEMPO
        fi
        
        echo "  Rep $rep/$REPETICIONES: ${TIEMPO_SEG}s ($PORCENTAJE%)"
        echo "$threads,$rep,$TIEMPO_SEG" >> "$RESULTADOS"
    done
    echo ""
done

echo "=========================================="
echo "  Experimentos completados"
echo "=========================================="
echo "Resultados guardados en: $RESULTADOS"
echo ""

# Generar estadísticas con Python
if command -v python3 &> /dev/null; then
    echo "Calculando estadísticas..."
    python3 calcular_speedup.py
fi
