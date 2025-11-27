import socket
import matplotlib.pyplot as plt
import matplotlib.patches as patches
import threading

FILAS, COLUMNAS = 5, 10
NUM_CELDAS = FILAS * COLUMNAS
estado = [False] * NUM_CELDAS
placas = ["" for _ in range(NUM_CELDAS)]

fig, ax = plt.subplots(figsize=(10, 5))
plt.ion()

def dibujar_tablero():
    ax.clear()
    ax.set_xlim(0, COLUMNAS)
    ax.set_ylim(0, FILAS)
    ax.set_xticks([])
    ax.set_yticks([])
    ax.set_title("Estado del Parqueadero (Rojo = Ocupado, Blanco = Libre)")
    for i in range(FILAS):
        for j in range(COLUMNAS):
            idx = i * COLUMNAS + j
            color = "red" if estado[idx] else "white"
            rect = patches.Rectangle((j, FILAS - i - 1), 1, 1, linewidth=1, edgecolor='black', facecolor=color)
            ax.add_patch(rect)
            if estado[idx]:
                ax.text(j + 0.5, FILAS - i - 0.5, placas[idx], ha='center', va='center', fontsize=8, color='white')
    plt.draw()
    plt.pause(0.1)

def actualizar_estado(mensaje):
    partes = mensaje.split("|")
    if len(partes) < 3:
        return
    tipo = partes[0].strip()
    placa = partes[1].split(":")[1].strip()
    posicion = int(partes[2].split(":")[1].strip()) - 1
    if tipo == "INGRESO":
        estado[posicion] = True
        placas[posicion] = placa
    elif tipo == "SALIDA":
        estado[posicion] = False
        placas[posicion] = ""
    dibujar_tablero()

def escuchar_servidor():
    HOST = "127.0.0.1"
    PORT = 8080
    s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    s.connect((HOST, PORT))
    while True:
        data = s.recv(2048)
        if not data:
            break
        mensaje = data.decode("utf-8")
        actualizar_estado(mensaje)

threading.Thread(target=escuchar_servidor, daemon=True).start()
dibujar_tablero()
plt.show(block=True)
