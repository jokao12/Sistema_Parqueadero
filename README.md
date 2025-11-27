# Sistema Cliente-Servidor Parqueadero Integrado

## 📌 Introducción
Este proyecto implementa un **sistema cliente-servidor en C++ para Windows** que simula la gestión de un parqueadero. El cliente envía información de 10 vehículos (placa, posición, hora de ingreso y salida) al servidor mediante **sockets Winsock**. Además, se integra un **tablero visual en Python** que muestra en tiempo real las posiciones ocupadas y libres del parqueadero.

## 🔍 Arquitectura del Sistema
- **Cliente (C++)**: Genera placas aleatorias, asigna posiciones y envía datos al servidor.
- **Servidor (C++)**: Recibe los datos y los transmite al tablero Python.
- **Librería dinámica (placa_lib.dll)**: Genera placas aleatorias.
- **Tablero Python (matplotlib)**: Representa gráficamente el estado del parqueadero (50 posiciones).

## ✅ Requisitos
- Windows 10/11
- MinGW64 (para compilar C++)
- Python 3.x
- Librería `matplotlib` para Python

## ⚙️ Instalación y Compilación
1. **Abrir Git Bash o CMD** y navegar a la carpeta del proyecto:
```bash
cd /c/Users/TuUsuario/Escritorio/Sistema_Parqueadero_Integrado
```

2. **Compilar la librería dinámica**:
```bash
g++ -shared -o placa_lib.dll placa_lib.cpp -Wl,--out-implib,libplaca_lib.a
```

3. **Compilar el servidor**:
```bash
g++ server.cpp -o server.exe -lws2_32
```

4. **Compilar el cliente**:
```bash
g++ client.cpp -o client.exe -lws2_32 -L. -lplaca_lib
```

## ▶️ Ejecución
1. **Ejecutar el servidor**:
```bash
./server.exe
```

2. **Ejecutar el cliente (en otra ventana)**:
```bash
./client.exe
```

3. **Ejecutar el tablero en Python**:
```bash
pip install matplotlib
python tablero_parqueadero.py
```

El tablero mostrará las 50 posiciones del parqueadero:
- **Rojo** = ocupado (con número de placa).
- **Blanco** = libre.

## 🌐 Subir a GitHub
1. Crear repositorio en GitHub.
2. Conectar el proyecto:
```bash
git init
git add .
git commit -m "Proyecto Sistema Parqueadero Integrado"
git branch -M main
git remote add origin https://github.com/TuUsuario/Sistema_Parqueadero.git
git push -u origin main
```

## 📂 Estructura del Proyecto
```
Sistema_Parqueadero_Integrado/
├── client.cpp
├── server.cpp
├── placa_lib.cpp
├── placa_lib.h
├── tablero_parqueadero.py
├── README.md
└── UML.png
```

## 📊 UML del Sistema
El diagrama UML describe:
- **Clases**: Cliente, Servidor, Librería, Tablero.
- **Métodos**: generarPlaca(), enviarDatos(), recibirDatos(), actualizarTablero().
- **Relaciones**: Cliente usa Librería, Servidor comunica con Tablero.
