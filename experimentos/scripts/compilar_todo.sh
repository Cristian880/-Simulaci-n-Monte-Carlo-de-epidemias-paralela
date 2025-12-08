#!/bin/bash

# Script para compilar todas las versiones
set -e

echo "=========================================="
echo "  Compilando todas las versiones"
echo "=========================================="

# Compilar versión secuencial
echo "1. Compilando versión SECUENCIAL..."
cd ../../secuencial
make clean
make
echo "   ✓ sir_seq compilado"

# Compilar versión paralela
echo "2. Compilando versión PARALELA..."
cd ../paralelo
make clean
make
echo "   ✓ sir_omp compilado"

# Compilar validación
echo "3. Compilando VALIDACIÓN..."
cd ../validacion
make clean
make
echo "   ✓ validar compilado"

cd ../experimentos/scripts

echo ""
echo "=========================================="
echo "  Compilación completada exitosamente"
echo "=========================================="
echo ""
