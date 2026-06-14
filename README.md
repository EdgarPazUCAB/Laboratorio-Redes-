# Laboratorio de Redes - Sistema de Transferencia de Archivos (Sockets C++)

Este proyecto implementa una arquitectura **Cliente-Servidor** para el intercambio de archivos utilizando la programación de sockets TCP en lenguaje **C++**. El sistema es multiplataforma, permitiendo la comunicación fluida entre un cliente alojado en **Windows 11** y un servidor corriendo en una máquina virtual (o máquina física) con **Linux Mint** configurada en modo "Adaptador Puente".

---

## 🛠️ Requisitos y Dependencias

### Servidor (Linux Mint)
* **Compilador:** `g++` (GCC)
* **Herramientas base:** `build-essential` para la compilación de binarios.
* **Librerías de red:** Sockets nativos POSIX (`<sys/socket.h>`, `<arpa/inet.h>`).

### Cliente (Windows 11)
* **Compilador:** `g++` (MinGW / GCC para Windows) o herramientas de compilación de Visual Studio.
* **Librerías de red:** API Winsock2 (`<winsock2.h>`, `<ws2tcpip.h>`).
* **Dependencia de enlace:** Se debe vincular la librería del sistema `ws2_32.lib` durante la compilación.

---

## 🚀 Guía de Configuración Paso a Paso

### 1. Configuración del Servidor (Linux Mint)

1. **Instalar dependencias de compilación:**
   Abre una terminal y ejecuta el siguiente comando para asegurarte de tener el compilador listo:
   ```bash
   sudo apt update && sudo apt install build-essential g++ -y

```

2. **Compilar el servidor:**
Navega hasta la carpeta donde se encuentra `server.cpp` y compílalo:
```bash
g++ server.cpp -o server

```


3. **Habilitar el puerto en el Firewall:**
Por defecto, Linux podría bloquear las conexiones entrantes en el puerto `8080`. Permite el tráfico con:
```bash
sudo ufw allow 8080/tcp

```


4. **Obtener la dirección IP del Servidor:**
Para que el cliente sepa a dónde conectarse, averigua la IP local asignada por el router:
```bash
ip a

```


*Busca la interfaz de red activa (ej. `enp0s3` o `eth0`) y anota la dirección IP que acompaña a la palabra `inet` (Ejemplo: `192.168.1.7`).*
5. **Iniciar el servidor:**
```bash
./server

```


*El servidor se quedará escuchando conexiones en el puerto `8080`.*

---

### 2. Configuración del Cliente (Windows 11)

1. **Compilar el cliente desde PowerShell o CMD:**
Abre la consola de Windows, navega hasta la carpeta del proyecto y compila enlazando la librería de red de Windows (`-lws2_32`):
```powershell
g++ client.cpp -o client.exe -lws2_32

```


2. **Consideración de Ejecución en PowerShell:**
PowerShell no ejecuta programas de la carpeta actual por motivos de seguridad a menos que indiques explícitamente la ruta. Usa siempre `.\` antes del ejecutable.

---

## 🧪 Demostración de Funcionamiento (Pruebas)

### Caso A: Subir un archivo (Upload - De Windows a Linux)

Envía cualquier archivo desde tu ruta local en Windows hacia el directorio de trabajo del servidor Linux.

* **Sintaxis:** `.\client.exe <IP_SERVIDOR> U "<NOMBRE_ARCHIVO>"`
* **Ejemplo:**
```powershell
.\client.exe 192.168.1.7 U "Práctica_6.pdf"

```


* **Resultado:** El cliente mostrará *"Archivo subido con éxito"*. En el servidor Linux verás el aviso de recepción y el archivo aparecerá en la carpeta local (compruébalo ejecutando `ls` en Linux).

### Caso B: Descargar un archivo (Download - De Linux a Windows)

Solicita y descarga un archivo que se encuentre almacenado en el servidor Linux hacia tu máquina Windows.

* **Sintaxis:** `.\client.exe <IP_SERVIDOR> D "<NOMBRE_ARCHIVO>"`
* **Ejemplo:**
```powershell
.\client.exe 192.168.1.7 D "documento_servidor.txt"

```


* **Resultado:** El archivo se transferirá de forma binaria e íntegra y se guardará automáticamente en tu carpeta local de Windows.

