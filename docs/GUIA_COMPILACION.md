# Guía de Compilación - Proyecto SIR Paralelo

## Requisitos del Sistema

### Linux (Recomendado)
- GCC 9.0 o superior con OpenMP
- GNU Make
- Python 3.7+

### Instalación de dependencias

#### Ubuntu/Debian
\`\`\`bash
sudo apt-get update
sudo apt-get install build-essential libomp-dev python3 python3-pip

pip3 install numpy matplotlib imageio pandas scipy Pillow
\`\`\`

#### Fedora/RHEL
\`\`\`bash
sudo dnf groupinstall "Development Tools"
sudo dnf install libomp-devel python3 python3-pip

pip3 install numpy matplotlib imageio pandas scipy Pillow
\`\`\`

#### macOS (con Homebrew)
\`\`\`bash
brew install gcc libomp python@3.9

pip3 install numpy matplotlib imageio pandas scipy Pillow
\`\`\`

## Compilación de Componentes

### 1. Versión Secuencial

\`\`\`bash
cd secuencial
make clean
make
\`\`\`

Genera: `bin/sir_seq` (ejecutable secuencial)

### 2. Versión Paralela

\`\`\`bash
cd paralelo
make clean
make
\`\`\`

Genera: `bin/sir_omp` (ejecutable paralelo con OpenMP)

### 3. Herramientas de Validación

\`\`\`bash
cd validacion
make clean
make
\`\`\`

Genera: `bin/validar` (programa de validación)

### Compilar TODO de una vez

\`\`\`bash
cd experimentos/scripts
bash compilar_todo.sh
\`\`\`

Compila las tres versiones automáticamente.

## Verificación de Compilación

\`\`\`bash
# Verificar que OpenMP está disponible
echo "int main(){return 0;}" | gcc -fopenmp -xc - && echo "✓ OpenMP OK" || echo "✗ OpenMP NO OK"

# Verificar Python y módulos
python3 -c "import numpy, matplotlib, imageio, pandas; print('✓ Python OK')"

# Listar ejecutables compilados
ls secuencial/bin/sir_seq
ls paralelo/bin/sir_omp
ls validacion/bin/validar
\`\`\`

## Limpieza

\`\`\`bash
# Limpiar archivos objeto y ejecutables
cd secuencial && make clean && cd ..
cd paralelo && make clean && cd ..
cd validacion && make clean && cd ..

# Opción: limpiar TODO (archivos temporales + datos)
bash experimentos/scripts/limpiar.sh
\`\`\`

## Troubleshooting de Compilación

### Error: "omp.h: No such file or directory"

OpenMP no está instalado. Instalar:
\`\`\`bash
# Ubuntu/Debian
sudo apt-get install libomp-dev

# Fedora/RHEL
sudo dnf install libomp-devel

# macOS
brew install libomp
\`\`\`

### Error: "gcc: command not found"

GCC no está instalado. Instalar suite de compilación:
\`\`\`bash
# Ubuntu/Debian
sudo apt-get install build-essential

# Fedora/RHEL
sudo dnf groupinstall "Development Tools"
\`\`\`

### Advertencias durante compilación

Son normales. Pueden ignorarse si la compilación termina exitosamente.

\`\`\`
warning: unused variable 'xxx'  → Normal, no afecta funcionamiento
\`\`\`
