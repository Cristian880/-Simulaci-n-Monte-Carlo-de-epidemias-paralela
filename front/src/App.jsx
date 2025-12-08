import React, { useState, useEffect, useRef } from 'react';
import { Play, Pause, RotateCcw, Upload, Info, TrendingUp, Activity, Users, Skull } from 'lucide-react';
import { LineChart, Line, XAxis, YAxis, CartesianGrid, Tooltip, Legend, ResponsiveContainer, Area, AreaChart } from 'recharts';

const SIRVisualization = () => {
  const [simulationData, setSimulationData] = useState(null);
  const [currentDay, setCurrentDay] = useState(0);
  const [isPlaying, setIsPlaying] = useState(false);
  const [playbackSpeed, setPlaybackSpeed] = useState(100);
  const [gridSize, setGridSize] = useState(100);
  const [showStats, setShowStats] = useState(true);
  
  const canvasRef = useRef(null);
  const intervalRef = useRef(null);

  // los estados
  const STATE_COLORS = {
    0: { r: 0, g: 200, b: 0, name: 'Susceptible' },
    1: { r: 255, g: 0, b: 0, name: 'Infectado' },
    2: { r: 0, g: 0, b: 255, name: 'Recuperado' },
    3: { r: 0, g: 0, b: 0, name: 'Muerto' }
  };

  // Generar datos de simulación de ejemplo
  const generateDemoSimulation = () => {
    const days = 365;
    const totalPop = gridSize * gridSize;
    const data = [];
    
    let S = totalPop - 100;
    let I = 100;
    let R = 0;
    let D = 0;
    
    for (let day = 0; day < days; day++) {
      const beta = 0.3;
      const gamma = 0.1;
      const mu = 0.02;
      
      const newInfections = Math.floor(beta * S * I / totalPop);
      const newRecoveries = Math.floor(gamma * I);
      const newDeaths = Math.floor(mu * I);
      
      S = Math.max(0, S - newInfections);
      I = Math.max(0, I + newInfections - newRecoveries - newDeaths);
      R = R + newRecoveries;
      D = D + newDeaths;
      
      const grid = generateGridState(day, S, I, R, D, totalPop);
      
      data.push({
        day,
        S,
        I,
        R,
        D,
        nuevos_infectados: newInfections,
        R0_efectivo: I > 0 ? (newInfections / I).toFixed(2) : 0,
        grid
      });
    }
    
    return data;
  };

  const generateGridState = (day, S, I, R, D, totalPop) => {
    const grid = new Uint8Array(gridSize * gridSize);
    let remaining = { S, I, R, D };
    
    const centerX = gridSize / 2;
    const centerY = gridSize / 2;
    
    for (let i = 0; i < gridSize; i++) {
      for (let j = 0; j < gridSize; j++) {
        const idx = i * gridSize + j;
        const distance = Math.sqrt((i - centerX) ** 2 + (j - centerY) ** 2);
        
        const rand = Math.random();
        const dayFactor = day / 365;
        
        if (remaining.I > 0 && rand < 0.1 * (1 - distance / gridSize)) {
          grid[idx] = 1;
          remaining.I--;
        } else if (remaining.R > 0 && rand < 0.5 * dayFactor) {
          grid[idx] = 2;
          remaining.R--;
        } else if (remaining.D > 0 && rand < 0.05 * dayFactor) {
          grid[idx] = 3;
          remaining.D--;
        } else if (remaining.S > 0) {
          grid[idx] = 0;
          remaining.S--;
        } else {
          grid[idx] = 0;
        }
      }
    }
    
    return grid;
  };

  // Inicializar con datos demo
  useEffect(() => {
    const demoData = generateDemoSimulation();
    setSimulationData(demoData);
  }, [gridSize]);

  // Dibujar grilla en canvas
  useEffect(() => {
    if (!canvasRef.current || !simulationData) return;
    
    const canvas = canvasRef.current;
    const ctx = canvas.getContext('2d');
    const data = simulationData[currentDay];
    
    if (!data || !data.grid) return;
    
    const cellSize = Math.floor(600 / gridSize);
    canvas.width = gridSize * cellSize;
    canvas.height = gridSize * cellSize;
    
    for (let i = 0; i < gridSize; i++) {
      for (let j = 0; j < gridSize; j++) {
        const idx = i * gridSize + j;
        const state = data.grid[idx];
        const color = STATE_COLORS[state] || STATE_COLORS[0];
        
        ctx.fillStyle = `rgb(${color.r}, ${color.g}, ${color.b})`;
        ctx.fillRect(j * cellSize, i * cellSize, cellSize, cellSize);
      }
    }
  }, [currentDay, simulationData, gridSize]);

  // Control de reproducción
  useEffect(() => {
    if (isPlaying && simulationData) {
      intervalRef.current = setInterval(() => {
        setCurrentDay(prev => {
          if (prev >= simulationData.length - 1) {
            setIsPlaying(false);
            return prev;
          }
          return prev + 1;
        });
      }, playbackSpeed);
    } else {
      if (intervalRef.current) {
        clearInterval(intervalRef.current);
      }
    }
    
    return () => {
      if (intervalRef.current) {
        clearInterval(intervalRef.current);
      }
    };
  }, [isPlaying, playbackSpeed, simulationData]);

  // Manejar carga de archivo CSV
  const handleFileUpload = async (event) => {
    const file = event.target.files[0];
    if (!file) return;
    
    try {
      const text = await file.text();
      const lines = text.trim().split('\n');
      
      const data = lines.slice(1).map(line => {
        const values = line.split(',');
        return {
          day: parseInt(values[0]),
          S: parseInt(values[1]),
          I: parseInt(values[2]),
          R: parseInt(values[3]),
          D: parseInt(values[4]),
          nuevos_infectados: parseInt(values[5]),
          R0_efectivo: parseFloat(values[6])
        };
      });
      
      setSimulationData(data);
      setCurrentDay(0);
      alert('Datos cargados exitosamente');
    } catch (error) {
      alert('Error al cargar el archivo: ' + error.message);
    }
  };

  if (!simulationData) {
    return (
      <div className="flex items-center justify-center h-screen bg-gray-900">
        <div className="text-white text-xl">Cargando simulación...</div>
      </div>
    );
  }

  const currentData = simulationData[currentDay];
  const maxInfected = Math.max(...simulationData.map(d => d.I));
  const peakDay = simulationData.findIndex(d => d.I === maxInfected);

  return (
    <div className="min-h-screen bg-gradient-to-br from-gray-900 via-blue-900 to-gray-900 text-white p-6">
      {/* Header */}
      <div className="max-w-7xl mx-auto mb-6">
        <div className="flex items-center justify-between mb-4">
          <div>
            <h1 className="text-4xl font-bold mb-2">Simulación SIR Epidemiológica</h1>
            <p className="text-gray-300">Modelo de propagación en grilla {gridSize}×{gridSize} celdas</p>
          </div>
          
          <div className="flex gap-3">
            <label className="bg-blue-600 hover:bg-blue-700 px-4 py-2 rounded-lg cursor-pointer flex items-center gap-2">
              <Upload size={20} />
              <span>Cargar CSV</span>
              <input
                type="file"
                accept=".csv"
                onChange={handleFileUpload}
                className="hidden"
              />
            </label>
            
            <button
              onClick={() => setShowStats(!showStats)}
              className="bg-purple-600 hover:bg-purple-700 px-4 py-2 rounded-lg flex items-center gap-2"
            >
              <Info size={20} />
              {showStats ? 'Ocultar' : 'Mostrar'} Stats
            </button>
          </div>
        </div>

        {/* Métricas principales */}
        <div className="grid grid-cols-4 gap-4 mb-6">
          <div className="bg-green-600 bg-opacity-20 border border-green-500 rounded-lg p-4">
            <div className="flex items-center gap-3 mb-2">
              <Users size={24} className="text-green-400" />
              <span className="text-sm text-gray-300">Susceptibles</span>
            </div>
            <div className="text-3xl font-bold">{currentData.S.toLocaleString()}</div>
            <div className="text-sm text-gray-400">
              {((currentData.S / (gridSize * gridSize)) * 100).toFixed(1)}%
            </div>
          </div>

          <div className="bg-red-600 bg-opacity-20 border border-red-500 rounded-lg p-4">
            <div className="flex items-center gap-3 mb-2">
              <Activity size={24} className="text-red-400" />
              <span className="text-sm text-gray-300">Infectados</span>
            </div>
            <div className="text-3xl font-bold">{currentData.I.toLocaleString()}</div>
            <div className="text-sm text-gray-400">
              {((currentData.I / (gridSize * gridSize)) * 100).toFixed(1)}%
            </div>
          </div>

          <div className="bg-blue-600 bg-opacity-20 border border-blue-500 rounded-lg p-4">
            <div className="flex items-center gap-3 mb-2">
              <TrendingUp size={24} className="text-blue-400" />
              <span className="text-sm text-gray-300">Recuperados</span>
            </div>
            <div className="text-3xl font-bold">{currentData.R.toLocaleString()}</div>
            <div className="text-sm text-gray-400">
              {((currentData.R / (gridSize * gridSize)) * 100).toFixed(1)}%
            </div>
          </div>

          <div className="bg-gray-600 bg-opacity-20 border border-gray-500 rounded-lg p-4">
            <div className="flex items-center gap-3 mb-2">
              <Skull size={24} className="text-gray-400" />
              <span className="text-sm text-gray-300">Muertos</span>
            </div>
            <div className="text-3xl font-bold">{currentData.D.toLocaleString()}</div>
            <div className="text-sm text-gray-400">
              {((currentData.D / (gridSize * gridSize)) * 100).toFixed(1)}%
            </div>
          </div>
        </div>
      </div>

      {/* Contenido principal */}
      <div className="max-w-7xl mx-auto grid grid-cols-1 lg:grid-cols-2 gap-6">
        {/* Visualización de grilla */}
        <div className="bg-gray-800 rounded-xl p-6 shadow-2xl">
          <div className="flex items-center justify-between mb-4">
            <h2 className="text-2xl font-bold">Día {currentDay} de {simulationData.length - 1}</h2>
            
            <div className="flex gap-2">
              <button
                onClick={() => setGridSize(50)}
                className={`px-3 py-1 rounded ${gridSize === 50 ? 'bg-blue-600' : 'bg-gray-700'}`}
              >
                50×50
              </button>
              <button
                onClick={() => setGridSize(100)}
                className={`px-3 py-1 rounded ${gridSize === 100 ? 'bg-blue-600' : 'bg-gray-700'}`}
              >
                100×100
              </button>
            </div>
          </div>

          <div className="flex justify-center mb-4">
            <canvas
              ref={canvasRef}
              className="border-2 border-gray-700 rounded-lg"
              style={{ maxWidth: '100%', height: 'auto' }}
            />
          </div>

          {/* Leyenda */}
          <div className="flex justify-center gap-6 mb-4">
            <div className="flex items-center gap-2">
              <div className="w-4 h-4 bg-green-500 rounded"></div>
              <span className="text-sm">Susceptible</span>
            </div>
            <div className="flex items-center gap-2">
              <div className="w-4 h-4 bg-red-500 rounded"></div>
              <span className="text-sm">Infectado</span>
            </div>
            <div className="flex items-center gap-2">
              <div className="w-4 h-4 bg-blue-500 rounded"></div>
              <span className="text-sm">Recuperado</span>
            </div>
            <div className="flex items-center gap-2">
              <div className="w-4 h-4 bg-black border border-gray-600 rounded"></div>
              <span className="text-sm">Muerto</span>
            </div>
          </div>

          {/* Controles de reproducción */}
          <div className="space-y-4">
            <input
              type="range"
              min="0"
              max={simulationData.length - 1}
              value={currentDay}
              onChange={(e) => setCurrentDay(parseInt(e.target.value))}
              className="w-full"
            />

            <div className="flex items-center justify-between">
              <div className="flex gap-3">
                <button
                  onClick={() => setIsPlaying(!isPlaying)}
                  className="bg-blue-600 hover:bg-blue-700 px-6 py-3 rounded-lg flex items-center gap-2 font-semibold"
                >
                  {isPlaying ? <Pause size={20} /> : <Play size={20} />}
                  {isPlaying ? 'Pausar' : 'Reproducir'}
                </button>

                <button
                  onClick={() => setCurrentDay(0)}
                  className="bg-gray-700 hover:bg-gray-600 px-4 py-3 rounded-lg"
                >
                  <RotateCcw size={20} />
                </button>
              </div>

              <div className="flex items-center gap-3">
                <span className="text-sm">Velocidad:</span>
                <select
                  value={playbackSpeed}
                  onChange={(e) => setPlaybackSpeed(parseInt(e.target.value))}
                  className="bg-gray-700 px-3 py-2 rounded-lg"
                >
                  <option value="200">0.5x</option>
                  <option value="100">1x</option>
                  <option value="50">2x</option>
                  <option value="25">4x</option>
                </select>
              </div>
            </div>
          </div>
        </div>

        {/* Gráficas */}
        <div className="space-y-6">
          {/* Gráfica de evolución temporal */}
          <div className="bg-gray-800 rounded-xl p-6 shadow-2xl">
            <h2 className="text-2xl font-bold mb-4">Evolución Temporal</h2>
            <ResponsiveContainer width="100%" height={250}>
              <AreaChart data={simulationData.slice(0, currentDay + 1)}>
                <CartesianGrid strokeDasharray="3 3" stroke="#444" />
                <XAxis dataKey="day" stroke="#888" />
                <YAxis stroke="#888" />
                <Tooltip
                  contentStyle={{ backgroundColor: '#1f2937', border: '1px solid #374151' }}
                />
                <Legend />
                <Area type="monotone" dataKey="S" stackId="1" stroke="#10b981" fill="#10b981" fillOpacity={0.6} name="Susceptibles" />
                <Area type="monotone" dataKey="I" stackId="1" stroke="#ef4444" fill="#ef4444" fillOpacity={0.6} name="Infectados" />
                <Area type="monotone" dataKey="R" stackId="1" stroke="#3b82f6" fill="#3b82f6" fillOpacity={0.6} name="Recuperados" />
                <Area type="monotone" dataKey="D" stackId="1" stroke="#6b7280" fill="#6b7280" fillOpacity={0.6} name="Muertos" />
              </AreaChart>
            </ResponsiveContainer>
          </div>

          {/* Curva epidémica */}
          <div className="bg-gray-800 rounded-xl p-6 shadow-2xl">
            <h2 className="text-2xl font-bold mb-4">Curva Epidémica</h2>
            <ResponsiveContainer width="100%" height={250}>
              <LineChart data={simulationData.slice(0, currentDay + 1)}>
                <CartesianGrid strokeDasharray="3 3" stroke="#444" />
                <XAxis dataKey="day" stroke="#888" />
                <YAxis stroke="#888" />
                <Tooltip
                  contentStyle={{ backgroundColor: '#1f2937', border: '1px solid #374151' }}
                />
                <Legend />
                <Line type="monotone" dataKey="I" stroke="#ef4444" strokeWidth={3} dot={false} name="Infectados Activos" />
              </LineChart>
            </ResponsiveContainer>
            
            {showStats && (
              <div className="mt-4 grid grid-cols-2 gap-4 text-sm">
                <div className="bg-gray-900 p-3 rounded">
                  <div className="text-gray-400">Pico Máximo</div>
                  <div className="text-xl font-bold text-red-400">{maxInfected.toLocaleString()}</div>
                  <div className="text-gray-500">Día {peakDay}</div>
                </div>
                <div className="bg-gray-900 p-3 rounded">
                  <div className="text-gray-400">R₀ Efectivo</div>
                  <div className="text-xl font-bold text-yellow-400">{currentData.R0_efectivo}</div>
                  <div className="text-gray-500">Actual</div>
                </div>
              </div>
            )}
          </div>
        </div>
      </div>

      {/* Información adicional */}
      {showStats && (
        <div className="max-w-7xl mx-auto mt-6 bg-gray-800 rounded-xl p-6 shadow-2xl">
          <h2 className="text-2xl font-bold mb-4">Parámetros del Modelo</h2>
          <div className="grid grid-cols-3 gap-6">
            <div>
              <div className="text-gray-400 text-sm mb-1">β (Beta) - Tasa de Contagio</div>
              <div className="text-2xl font-bold">0.30</div>
              <div className="text-gray-500 text-sm">Probabilidad de transmisión</div>
            </div>
            <div>
              <div className="text-gray-400 text-sm mb-1">γ (Gamma) - Tasa de Recuperación</div>
              <div className="text-2xl font-bold">0.10</div>
              <div className="text-gray-500 text-sm">Probabilidad de recuperación</div>
            </div>
            <div>
              <div className="text-gray-400 text-sm mb-1">μ (Mu) - Tasa de Mortalidad</div>
              <div className="text-2xl font-bold">0.02</div>
              <div className="text-gray-500 text-sm">Probabilidad de muerte</div>
            </div>
          </div>
        </div>
      )}
    </div>
  );
};

export default SIRVisualization;