#!/bin/bash

# Script para limpiar archivos temporales

echo "Limpiando archivos temporales..."

# Limpiar directorios build
cd ../../secuencial && make clean && cd ..
cd paralelo && make clean && cd ..
cd validacion && make clean && cd ..
cd experimentos/scripts

# Limpiar datos
rm -f ../../datos/tiempos_scaling.csv
rm -f ../../datos/estadisticas_scaling.csv
rm -rf ../../datos/snapshots/
rm -f ../../datos/estadisticas_*.csv

# Limpiar visualización
rm -f ../../visualizacion/output/*.gif
rm -f ../../visualizacion/output/*.png
rm -f ../../visualizacion/output/*.mp4

echo "Limpieza completada."
