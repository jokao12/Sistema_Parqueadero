# Sistema Cliente-Servidor Parqueadero Integrado

## Compilación en MinGW64
```bash
# 1. Entrar a la carpeta
cd /c/Users/TuUsuario/Escritorio/Sistema_Parqueadero_Integrado

# 2. Compilar librería con archivo de importación
g++ -shared -o placa_lib.dll placa_lib.cpp -Wl,--out-implib,libplaca_lib.a

# 3. Compilar servidor
g++ server.cpp -o server.exe -lws2_32

# 4. Compilar cliente
g++ client.cpp -o client.exe -lws2_32 -L. -lplaca_lib

# 5. Ejecutar servidor
./server.exe

# 6. Ejecutar cliente (en otra ventana)
./client.exe

# 7. Ejecutar tablero en Python
pip install matplotlib
python tablero_parqueadero.py
```

## Subir a GitHub
```bash
git init
git add .
git commit -m "Proyecto Sistema Parqueadero Integrado"
git branch -M main
git remote add origin https://github.com/TuUsuario/Sistema_Parqueadero.git
git push -u origin main
```
