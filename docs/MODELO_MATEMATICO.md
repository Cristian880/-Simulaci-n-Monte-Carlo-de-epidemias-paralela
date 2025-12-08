# Modelo Matemático - SIR Epidemiológico

## Ecuaciones Continuas

El modelo SIR continuo está descrito por:

$$\frac{dS}{dt} = -\beta S I$$

$$\frac{dI}{dt} = \beta S I - \gamma I - \mu I$$

$$\frac{dR}{dt} = \gamma I$$

$$\frac{dD}{dt} = \mu I$$

### Significado de Parámetros

| Símbolo | Nombre | Rango | Descripción |
|---------|--------|-------|-------------|
| S(t) | Susceptibles | [0, N] | Individuos no infectados |
| I(t) | Infectados | [0, N] | Individuos con enfermedad activa |
| R(t) | Recuperados | [0, N] | Individuos inmunizados por infección |
| D(t) | Muertos | [0, N] | Individuos fallecidos |
| β | Tasa de contagio | 0.3 | Prob. de transmisión por contacto |
| γ | Tasa de recuperación | 0.1 | Prob. de recuperación por día |
| μ | Tasa de mortalidad | 0.02 | Prob. de muerte por día |
| N | Población total | 10^6 | Número total de individuos |

### Propiedades

**Conservación de masa:**
$$S(t) + I(t) + R(t) + D(t) = N$$

**Número reproductivo básico (R₀):**
$$R_0 = \frac{\beta}{\gamma + \mu}$$

Para nuestros parámetros:
$$R_0 = \frac{0.3}{0.1 + 0.02} = \frac{0.3}{0.12} = 2.5$$

Esto significa que cada infectado contagia a 2.5 personas en promedio.

## Discretización en Autómatas Celulares

### Estado Celular

Cada celda (i,j) en la grilla puede estar en uno de 4 estados:
- **0**: SUSCEPTIBLE (S)
- **1**: INFECTADO (I)
- **2**: RECUPERADO (R)
- **3**: MUERTO (D)

### Vecindad de Moore

La interacción local se define en la vecindad de Moore (8 vecinos):

\`\`\`
[i-1,j-1] [i-1,j] [i-1,j+1]
[i,j-1]   [i,j]   [i,j+1]
[i+1,j-1] [i+1,j] [i+1,j+1]
\`\`\`

### Condiciones de Frontera

**Periódicas (Toroide):** Las fronteras se envuelven, simulando una población sin bordes:

$$i_{periódico} = (i + \Delta i + N) \mod N$$

### Regla de Actualización por Día

Se aplica simultáneamente a todas las celdas usando un buffer de escritura separado.

#### 1. Para Susceptibles (S)

\`\`\`
1. Contar infectados en vecindad: N_I ∈ [0, 8]
2. Si N_I > 0:
   - Calcular: P_infect = 1 - (1-β)^{N_I}
   - Si random() < P_infect → transición a INFECTADO
3. Si N_I = 0:
   - Permanece SUSCEPTIBLE
\`\`\`

**Justificación biológica:** La probabilidad de contagio es la complementaria de "no contagiarse de ninguno de los infectados".

#### 2. Para Infectados (I)

\`\`\`
1. Generar r = random() ∈ [0,1]
2. Si r < μ:
   - Transición a MUERTO → 2% de probabilidad
3. Si no, y r < μ + γ:
   - Transición a RECUPERADO → 10% de probabilidad
4. Si no (r ≥ μ + γ):
   - Permanece INFECTADO → 88% de probabilidad
\`\`\`

Orden de evaluación: muerte > recuperación > permanencia.

#### 3. Para Recuperados (R) y Muertos (D)

\`\`\`
R → R  (absorventes, inmunidad permanente)
D → D  (absorventes, muerte permanente)
\`\`\`

### Parámetros por Defecto

\`\`\`c
#define BETA 0.3      // Probabilidad de contagio
#define GAMMA 0.1     // Probabilidad de recuperación
#define MU 0.02       // Probabilidad de muerte
#define N 1000        // Grilla 1000×1000
#define DIAS 365      // 365 días de simulación
\`\`\`

## Dinámica Esperada

### Fase 1: Crecimiento Exponencial (Días 0-20)

- Pocos infectados generan epidemia
- I(t) crece exponencialmente
- S(t) disminuye rápidamente

$$I(t) \approx I_0 e^{(\beta - \gamma - \mu)t}$$

### Fase 2: Pico (Días 20-60)

- Máximo de infectados concurrentes
- Competencia: S disminuye, I alcanza máximo cuando dI/dt = 0
- Punto de inflexión: $S^* = \frac{\gamma + \mu}{\beta}$

En nuestro caso: $S^* = \frac{0.12}{0.3} = 0.4$ (40% de la población)

### Fase 3: Declive (Días 60-365)

- Inmunidad colectiva se aproxima
- I(t) disminuye exponencialmente
- Aproximación a equilibrio: $I \rightarrow 0$, $R + D \rightarrow N$

## Validación del Modelo

### Conservación de Población

\`\`\`
S(t) + I(t) + R(t) + D(t) = N para todo t
\`\`\`

Esta es una invariante que verifica correctitud.

### Sensibilidad de Parámetros

| Cambio | Efecto |
|--------|--------|
| ↑ β | Epidemia más rápida, pico mayor |
| ↓ β | Epidemia más lenta, pico menor |
| ↑ γ | Infecciones más cortas, pico menor |
| ↑ μ | Más muertes, menos recuperados |

## Referencias Epidemiológicas

- Kermack-McKendrick SIR model (1927)
- Keeling & Rohani "Modeling Infectious Diseases" (2008)
- Grassly & Fraser "Seasonal infectious disease epidemiology" (2006)

\`\`\`
