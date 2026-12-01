# Firmware Arduino - TP7

## Funcionamiento
El programa gestiona dos entradas digitales (`E1` y `E2`) y dos salidas digitales (`L1` y `L2`):
1. **Lectura de pulsadores:** Implementa filtrado antirrebote no bloqueante con `millis()` y detección de flanco ascendente (`HIGH`) para invertir el estado de cada salida (`estadoL1 = !estadoL1`) en cada pulsación.
2. **Recepción desde Processing:** Lee comandos de un carácter por puerto serie (`'1'` o `'2'`) para conmutar `L1` o `L2` desde la PC.
3. **Transmisión de estado:** Envía una trama CSV terminada en salto de línea (`e1,e2,l1,l2\n`) cada vez que ocurre un cambio de estado.

## Conexiones y esquema
- `E1` (Pulsador 1): Pin `X`
- `E2` (Pulsador 2): Pin `Y`
- `L1` (Salida/LED 1): Pin `Z`
- `L2` (Salida/LED 2): Pin `W`

![Circuito TP7](./circuito.png)

## Cómo compilar y cargar
- **PlatformIO (VS Code):** Abrir la carpeta `arduino/`, verificar `platformio.ini` y ejecutar **Upload** (o iniciar la simulación con `diagram.json` y `wokwi.toml`).
- **Arduino IDE:** Copiar el contenido de `src/main.cpp` en un sketch nuevo, seleccionar placa y puerto y presionar **Subir**.
