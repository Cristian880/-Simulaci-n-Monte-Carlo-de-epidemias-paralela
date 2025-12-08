#!/usr/bin/env python3

import pandas as pd
import os

DATA_DIR = "../../datos"
CSV_INPUT = os.path.join(DATA_DIR, "tiempos_scaling.csv")
CSV_OUTPUT = os.path.join(DATA_DIR, "estadisticas_scaling.csv")

print("Leyendo datos de experimentos...")
df = pd.read_csv(CSV_INPUT)

# Agrupar por threads y calcular estadísticas
grouped = df.groupby('threads')['tiempo_segundos'].agg(['mean', 'std', 'count'])
grouped.columns = ['tiempo_promedio', 'desviacion_std', 'repeticiones']

# Calcular speed-up y eficiencia
tiempo_1_thread = grouped.loc[1, 'tiempo_promedio']

grouped['speedup'] = tiempo_1_thread / grouped['tiempo_promedio']
grouped['eficiencia'] = grouped['speedup'] / grouped.index

grouped = grouped.reset_index()

print("\n========================================")
print("  RESULTADOS DE SCALING")
print("========================================\n")
print(grouped.to_string(index=False))

# Guardar a CSV
grouped.to_csv(CSV_OUTPUT, index=False)
print(f"\nResultados guardados en: {CSV_OUTPUT}")

# Mostrar resumen
print("\n========================================")
print("  ANÁLISIS DE ESCALABILIDAD")
print("========================================")
for idx, row in grouped.iterrows():
    threads = int(row['threads'])
    speedup = row['speedup']
    eficiencia = row['eficiencia']
    print(f"Threads: {threads:2d} | Speed-up: {speedup:.2f}x | Eficiencia: {eficiencia:.2%}")
