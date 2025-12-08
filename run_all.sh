#!/bin/bash
# Script maestro: ejecuta TODO en secuencia

set -e

BOLD='\033[1m'
GREEN='\033[0;32m'
BLUE='\033[0;34m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

echo -e "${BOLD}${BLUE}================================================${NC}"
echo -e "${BOLD}${BLUE}  SIMULACIÓN PARALELA DEL MODELO SIR${NC}"
echo -e "${BOLD}${BLUE}  Script de Ejecución Completo${NC}"
echo -e "${BOLD}${BLUE}================================================${NC}\n"

# PASO 1: COMPILAR
echo -e "${BOLD}${YELLOW}[1/6] Compilando todos los componentes...${NC}"
cd experimentos/scripts
bash compilar_todo.sh > /dev/null 2>&1 || bash compilar_todo.sh
cd ../..
echo -e "${GREEN}✓ Compilación completada${NC}\n"

# PASO 2: VALIDAR
echo -e "${BOLD}${YELLOW}[2/6] Validando correctitud...${NC}"
./validacion/bin/validar
echo -e "${GREEN}✓ Validación completada${NC}\n"

# PASO 3: SIMULAR SECUENCIAL
echo -e "${BOLD}${YELLOW}[3/6] Ejecutando simulación SECUENCIAL...${NC}"
./secuencial/bin/sir_seq
echo -e "${GREEN}✓ Simulación secuencial completada${NC}\n"

# PASO 4: SIMULAR PARALELO
echo -e "${BOLD}${YELLOW}[4/6] Ejecutando simulación PARALELA (${OMP_NUM_THREADS:-auto} threads)...${NC}"
./paralelo/bin/sir_omp
echo -e "${GREEN}✓ Simulación paralela completada${NC}\n"

# PASO 5: EXPERIMENTOS DE SCALING
echo -e "${BOLD}${YELLOW}[5/6] Ejecutando experimentos de Strong Scaling...${NC}"
echo -e "${YELLOW}Nota: esto toma 10-20 minutos...${NC}"
cd experimentos/scripts
bash run_scaling.sh > /dev/null 2>&1 || bash run_scaling.sh
cd ../..
echo -e "${GREEN}✓ Experimentos completados${NC}\n"

# PASO 6: VISUALIZACIONES
echo -e "${BOLD}${YELLOW}[6/6] Generando visualizaciones...${NC}"
cd visualizacion

# Instalar dependencias silenciosamente
pip3 install -q -r requirements.txt 2>/dev/null || true

# Generar visualizaciones
python3 generar_animacion.py > /dev/null 2>&1 || python3 generar_animacion.py
python3 graficar_speedup.py > /dev/null 2>&1 || python3 graficar_speedup.py
python3 graficar_metricas_sir.py > /dev/null 2>&1 || python3 graficar_metricas_sir.py

cd ..
echo -e "${GREEN}✓ Visualizaciones generadas${NC}\n"

# RESUMEN FINAL
echo -e "${BOLD}${GREEN}================================================${NC}"
echo -e "${BOLD}${GREEN}  PROYECTO COMPLETADO EXITOSAMENTE${NC}"
echo -e "${BOLD}${GREEN}================================================${NC}\n"

echo -e "${BOLD}Archivos generados:${NC}"
echo -e "  ${GREEN}datos/${NC}"
echo -e "    • estadisticas_seq.csv         (secuencial)"
echo -e "    • estadisticas_omp.csv         (paralelo)"
echo -e "    • tiempos_scaling.csv          (tiempos brutos)"
echo -e "    • estadisticas_scaling.csv     (resumen de scaling)"
echo -e "    • snapshots/                   (estados de la grilla)"
echo ""
echo -e "  ${GREEN}visualizacion/output/${NC}"
echo -e "    • animacion_secuencial.gif     (animación SIR)"
echo -e "    • animacion_paralelo.gif       (animación SIR)"
echo -e "    • animacion_comparacion.gif    (lado a lado)"
echo -e "    • speedup.png                  (gráfica de scaling)"
echo -e "    • metricas_sir.png             (gráficas epidémica)"
echo ""
echo -e "${BOLD}Próximos pasos:${NC}"
echo -e "  1. Ver animaciones: open visualizacion/output/*.gif"
echo -e "  2. Ver gráficas: open visualizacion/output/*.png"
echo -e "  3. Analizar datos: cat datos/estadisticas_scaling.csv"
echo ""
