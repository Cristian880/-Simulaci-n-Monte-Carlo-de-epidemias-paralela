#!/usr/bin/env python3
"""
Genera gráficas de métricas SIR: S, I, R, D vs tiempo
"""

import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
import os

def graficar_metricas():
    """Graficar S, I, R, D vs tiempo"""
    
    csv_seq = "../../datos/estadisticas_seq.csv"
    csv_par = "../../datos/estadisticas_omp.csv"
    
    # Verificar archivos
    archivos_encontrados = []
    if os.path.exists(csv_seq):
        archivos_encontrados.append(('secuencial', csv_seq))
    if os.path.exists(csv_par):
        archivos_encontrados.append(('paralelo', csv_par))
    
    if not archivos_encontrados:
        print("ERROR: No se encontraron archivos de estadísticas")
        return False
    
    print("Leyendo datos epidemiológicos...")
    
    # Crear figura con subplots
    fig, axes = plt.subplots(2, 2, figsize=(14, 10))
    fig.suptitle('Dinámica SIR: Propagación de Enfermedad', fontsize=16, fontweight='bold')
    
    for version, csv_file in archivos_encontrados:
        df = pd.read_csv(csv_file)
        dias = df['dia'].values
        S = df['S'].values
        I = df['I'].values
        R = df['R'].values
        D = df['D'].values
        
        # Plot 1: Todas las poblaciones
        ax = axes[0, 0]
        ax.plot(dias, S, label='Susceptibles', linewidth=2, alpha=0.8)
        ax.plot(dias, I, label='Infectados', linewidth=2, alpha=0.8)
        ax.plot(dias, R, label='Recuperados', linewidth=2, alpha=0.8)
        ax.plot(dias, D, label='Muertos', linewidth=2, alpha=0.8)
        ax.set_xlabel('Día', fontsize=11)
        ax.set_ylabel('Población', fontsize=11)
        ax.set_title('Evolución de Poblaciones SIR', fontsize=12, fontweight='bold')
        ax.grid(True, alpha=0.3)
        ax.legend(fontsize=10)
        
        # Plot 2: Solo infectados (curva epidémica)
        ax = axes[0, 1]
        ax.fill_between(dias, 0, I, alpha=0.3)
        ax.plot(dias, I, linewidth=2.5, color='#D62828')
        max_I = np.max(I)
        max_I_dia = np.argmax(I)
        ax.plot(max_I_dia, max_I, 'o', markersize=10, color='red')
        ax.text(max_I_dia, max_I, f'  Pico: {max_I}\n  Día: {max_I_dia}', 
                fontsize=10, fontweight='bold')
        ax.set_xlabel('Día', fontsize=11)
        ax.set_ylabel('Infectados', fontsize=11)
        ax.set_title('Curva Epidémica (Infectados)', fontsize=12, fontweight='bold')
        ax.grid(True, alpha=0.3)
        
        # Plot 3: Proporción acumulada
        ax = axes[1, 0]
        total = S + I + R + D
        ax.stackplot(dias, S, I, R, D, 
                    labels=['Susceptibles', 'Infectados', 'Recuperados', 'Muertos'],
                    alpha=0.7, colors=['#06A77D', '#D62828', '#2E86AB', '#555555'])
        ax.set_xlabel('Día', fontsize=11)
        ax.set_ylabel('Población', fontsize=11)
        ax.set_title('Composición de Población (Apilado)', fontsize=12, fontweight='bold')
        ax.legend(fontsize=9, loc='center left', bbox_to_anchor=(1, 0.5))
        ax.set_ylim([0, total[0]])
        
        # Plot 4: Nuevos infectados
        ax = axes[1, 1]
        nuevos_inf = df['nuevos_infectados'].values
        ax.bar(dias, nuevos_inf, color='#F77F00', alpha=0.7, edgecolor='black', linewidth=0.5)
        ax.set_xlabel('Día', fontsize=11)
        ax.set_ylabel('Nuevos Infectados', fontsize=11)
        ax.set_title('Nuevas Infecciones por Día', fontsize=12, fontweight='bold')
        ax.grid(True, alpha=0.3, axis='y')
    
    plt.tight_layout()
    
    # Guardar figura
    output_file = "output/metricas_sir.png"
    os.makedirs("output", exist_ok=True)
    plt.savefig(output_file, dpi=300, bbox_inches='tight')
    print(f"✓ Gráficas SIR guardadas en: {output_file}")
    
    # Mostrar resumen epidemiológico
    print("\n========================================")
    print("  RESUMEN EPIDEMIOLÓGICO")
    print("========================================")
    for version, csv_file in archivos_encontrados:
        df = pd.read_csv(csv_file)
        dias = df['dia'].values
        S = df['S'].values
        I = df['I'].values
        R = df['R'].values
        D = df['D'].values
        
        max_I = np.max(I)
        max_I_dia = np.argmax(I)
        
        print(f"\nVersión: {version.upper()}")
        print(f"  Pico máximo: {max_I} infectados (Día {max_I_dia})")
        print(f"  Recuperados final: {R[-1]}")
        print(f"  Muertos final: {D[-1]}")
        print(f"  Susceptibles final: {S[-1]}")
        print(f"  Tasa de ataque: {((R[-1] + D[-1]) / (S[0] + I[0] + R[0] + D[0]) * 100):.1f}%")
    
    return True

if __name__ == "__main__":
    print("\n========================================")
    print("  Graficando Métricas SIR")
    print("========================================\n")
    
    graficar_metricas()
    
    print("\n========================================\n")
