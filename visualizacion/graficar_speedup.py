#!/usr/bin/env python3
"""
Genera gráfica de speed-up vs número de threads
Lee los datos de tiempos_scaling.csv
"""

import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import os

def graficar_speedup():
    """Graficar speed-up y eficiencia"""
    
    csv_file = "../../datos/estadisticas_scaling.csv"
    
    if not os.path.exists(csv_file):
        print(f"ERROR: {csv_file} no encontrado")
        return False
    
    print("Leyendo datos de scaling...")
    df = pd.read_csv(csv_file)
    
    print("Generando gráficas...")
    
    # Crear figura con dos subplots
    fig, axes = plt.subplots(1, 2, figsize=(14, 5))
    
    # Plot 1: Speed-up
    ax1 = axes[0]
    threads = df['threads'].values
    speedup = df['speedup'].values
    
    # Línea ideal (speedup = threads)
    ideal_speedup = threads
    
    ax1.plot(threads, speedup, 'o-', linewidth=2, markersize=8, 
             label='Speed-up Real', color='#2E86AB')
    ax1.plot(threads, ideal_speedup, '--', linewidth=2, 
             label='Speed-up Ideal', color='#A23B72')
    
    ax1.set_xlabel('Número de Threads', fontsize=12, fontweight='bold')
    ax1.set_ylabel('Speed-up (T1/Tn)', fontsize=12, fontweight='bold')
    ax1.set_title('Speed-up vs Número de Threads', fontsize=14, fontweight='bold')
    ax1.grid(True, alpha=0.3)
    ax1.legend(fontsize=10)
    ax1.set_xticks(threads)
    
    # Plot 2: Eficiencia
    ax2 = axes[1]
    eficiencia = df['eficiencia'].values * 100
    
    colors = ['#06A77D' if e > 80 else '#F77F00' if e > 60 else '#D62828' for e in eficiencia]
    bars = ax2.bar(threads, eficiencia, color=colors, alpha=0.7, edgecolor='black', linewidth=1.5)
    
    ax2.axhline(y=100, color='gray', linestyle='--', linewidth=1, label='Eficiencia Ideal (100%)')
    ax2.set_xlabel('Número de Threads', fontsize=12, fontweight='bold')
    ax2.set_ylabel('Eficiencia (%)', fontsize=12, fontweight='bold')
    ax2.set_title('Eficiencia de Paralelización', fontsize=14, fontweight='bold')
    ax2.set_ylim([0, 120])
    ax2.set_xticks(threads)
    ax2.grid(True, axis='y', alpha=0.3)
    ax2.legend(fontsize=10)
    
    # Añadir valores en las barras
    for bar in bars:
        height = bar.get_height()
        ax2.text(bar.get_x() + bar.get_width()/2., height,
                f'{height:.1f}%', ha='center', va='bottom', fontsize=9, fontweight='bold')
    
    plt.tight_layout()
    
    # Guardar figura
    output_file = "output/speedup.png"
    os.makedirs("output", exist_ok=True)
    plt.savefig(output_file, dpi=300, bbox_inches='tight')
    print(f"✓ Gráfica guardada en: {output_file}")
    
    # Mostrar resumen
    print("\n========================================")
    print("  RESUMEN DE SCALING")
    print("========================================")
    for idx, row in df.iterrows():
        print(f"Threads: {int(row['threads']):2d} | Time: {row['tiempo_promedio']:7.2f}s | "
              f"Speed-up: {row['speedup']:5.2f}x | Eficiencia: {row['eficiencia']*100:6.1f}%")
    
    return True

if __name__ == "__main__":
    print("\n========================================")
    print("  Graficando Speed-up")
    print("========================================\n")
    
    graficar_speedup()
    
    print("\n========================================\n")
