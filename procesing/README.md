# Interfaz Gráfica en Processing - TP7

## Requisitos
- [Processing 4](https://processing.org/download) instalado.
- Librería `processing.serial` (incluida por defecto).
- Placa Arduino conectada por USB (o simulación activa con Wokwi + `socat`).

## Instrucciones para hacerlo funcionar
1. Cargar previamente el firmware de [`/arduino`](../arduino) en la placa y cerrar cualquier Monitor Serie abierto para no ocupar el puerto.
2. Abrir el archivo `TP7 Procesing/sketch_261123a/sketch_261123a.pde` desde Processing.
3. Verificar en `setup()` que la velocidad sea `9600` baudios y que el puerto serie coincida con el sistema operativo:
   - **Linux:** `/dev/ttyUSB0`, `/dev/ttyACM0` (o `/dev/pts/X` si se usa puente virtual `socat`).
   - **Windows:** `COM3`, `COM4`, etc. (detectado con `Serial.list()[0]`).
4. Presionar **Ejecutar (Play)**.

## Uso de la interfaz
- **Rectángulos `E1` y `E2`:** Se iluminan en verde cuando el pulsador físico está presionado (`1`) y en blanco en reposo (`0`).
- **Círculos `L1` y `L2`:** Reflejan el estado de cada salida; al hacer clic izquierdo sobre ellos se envía `'1'` o `'2'` por puerto serie para encender o apagar la salida en Arduino.
