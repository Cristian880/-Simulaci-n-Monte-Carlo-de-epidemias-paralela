#!/usr/bin/env python3
"""
Genera animación GIF de la simulación SIR
Lee snapshots del directorio de datos y crea una animación
"""

import numpy as np
import matplotlib.pyplot as plt
import matplotlib.patches as mpatches
import imageio
import glob
import os
from pathlib import Path

# Colores para estados
COLOR_MAP = {
    0: [0.0, 0.8, 0.0],      # SUSCEPTIBLE: Verde
    1: [1.0, 0.0, 0.0],      # INFECTADO: Rojo
    2: [0.0, 0.0, 1.0],      # RECUPERADO: Azul
    3: [0.0, 0.0, 0.0],      # MUERTO: Negro
}

def cargar_snapshot(filename):
    """Cargar un snapshot CSV como array"""
    try:
        data = np.loadtxt(filename, delimiter=',', dtype=np.uint8)
        return data
    except:
        return None

def crear_imagen_animacion(data, dia):
    """Crear imagen RGB a partir del snapshot"""
    h, w = data.shape
    img = np.zeros((h, w, 3), dtype=np.float32)
    
    for i in range(h):
        for j in range(w):
            estado = data[i, j]
            img[i, j, :] = COLOR_MAP.get(estado, [1, 1, 1])
    
    return img

def generar_animacion(snapshot_dir, output_file, version="secuencial"):
    """Generar GIF animada de los snapshots"""
    print(f"Generando animación para versión {version}...")
    
    # Buscar todos los snapshots
    pattern = os.path.join(snapshot_dir, f"snapshot_dia_*.csv")
    files = sorted(glob.glob(pattern))
    
    if not files:
        print(f"  ERROR: No se encontraron snapshots en {snapshot_dir}")
        return False
    
    print(f"  Encontrados {len(files)} snapshots")
    
    images = []
    
    for idx, filename in enumerate(files):
        data = cargar_snapshot(filename)
        if data is None:
            continue
        
        img = crear_imagen_animacion(data, idx)
        # Escalar imagen para mejor visibilidad
        img_scaled = np.repeat(np.repeat(img, 5, axis=0), 5, axis=1)
        images.append((img_scaled * 255).astype(np.uint8))
        
        if (idx + 1) % 10 == 0:
            print(f"    Procesados {idx + 1}/{len(files)} snapshots")
    
    if images:
        os.makedirs(os.path.dirname(output_file), exist_ok=True)
        imageio.mimsave(output_file, images, duration=0.1)
        print(f"  ✓ Animación guardada en: {output_file}")
        return True
    else:
        print(f"  ERROR: No se pudieron cargar snapshots")
        return False

def generar_animacion_comparativa(dir_seq, dir_par, output_file):
    """Generar animación lado a lado de secuencial vs paralelo"""
    print("Generando animación comparativa (secuencial vs paralelo)...")
    
    # Buscar snapshots
    files_seq = sorted(glob.glob(os.path.join(dir_seq, "snapshot_dia_*.csv")))
    files_par = sorted(glob.glob(os.path.join(dir_par, "snapshot_dia_*.csv")))
    
    if not files_seq or not files_par:
        print("  ERROR: No se encontraron snapshots para comparación")
        return False
    
    num_frames = min(len(files_seq), len(files_par))
    images = []
    
    for idx in range(num_frames):
        data_seq = cargar_snapshot(files_seq[idx])
        data_par = cargar_snapshot(files_par[idx])
        
        if data_seq is None or data_par is None:
            continue
        
        img_seq = crear_imagen_animacion(data_seq, idx)
        img_par = crear_imagen_animacion(data_par, idx)
        
        # Combinar lado a lado
        img_combined = np.concatenate([img_seq, img_par], axis=1)
        img_scaled = np.repeat(np.repeat(img_combined, 5, axis=0), 5, axis=1)
        images.append((img_scaled * 255).astype(np.uint8))
        
        if (idx + 1) % 10 == 0:
            print(f"  Procesados {idx + 1}/{num_frames} frames")
    
    if images:
        os.makedirs(os.path.dirname(output_file), exist_ok=True)
        imageio.mimsave(output_file, images, duration=0.1)
        print(f"  ✓ Animación comparativa guardada en: {output_file}")
        return True
    else:
        print(f"  ERROR: No se pudieron procesar frames")
        return False

if __name__ == "__main__":
    output_dir = "output"
    os.makedirs(output_dir, exist_ok=True)
    
    # Rutas de snapshots
    snapshot_seq = "../../datos/snapshots/secuencial"
    snapshot_par = "../../datos/snapshots/paralelo"
    
    # Generar animaciones
    print("\n========================================")
    print("  Generando Animaciones")
    print("========================================\n")
    
    if os.path.exists(snapshot_seq):
        generar_animacion(snapshot_seq, f"{output_dir}/animacion_secuencial.gif", "secuencial")
    else:
        print(f"Directorio no encontrado: {snapshot_seq}")
    
    if os.path.exists(snapshot_par):
        generar_animacion(snapshot_par, f"{output_dir}/animacion_paralelo.gif", "paralelo")
    else:
        print(f"Directorio no encontrado: {snapshot_par}")
    
    if os.path.exists(snapshot_seq) and os.path.exists(snapshot_par):
        generar_animacion_comparativa(snapshot_seq, snapshot_par, f"{output_dir}/animacion_comparacion.gif")
    
    print("\n========================================")
    print("  Animaciones completadas")
    print("========================================\n")
