# TP7 - Entorno Gráfico y Periférico

**Alumno:** Benjamín Renna  
**Video de funcionamiento:** [Ver video demostrativo](https://drive.google.com/file/d/1WlJikKwQmZ3aXDuAROKurlPB5MCMMR0L/view?usp=sharing)
Nota: Al final del video se enfoca la terminal de linux, ese comando es ejecutado para poder establecer la conexion serial mediante un puerto virtual

## Descripción del proyecto
Sistema de monitoreo y control bidireccional entre Arduino y una interfaz gráfica en Processing mediante comunicación serie (UART a 9600 baudios):
- **Entradas digitales (`E1`, `E2`):** Dos pulsadores físicos con antirrebote por software (`millis()`) y detección de flanco ascendente que conmutan las salidas y actualizan la pantalla en tiempo real.
- **Salidas digitales (`L1`, `L2`):** Dos indicadores controlables tanto desde los pulsadores físicos en Arduino como haciendo clic sobre los círculos en Processing.

## Estructura del repositorio
- [`/arduino`](./arduino): Código fuente en C++, configuración de PlatformIO/Wokwi y esquema del circuito.
- [`/procesing`](./procesing): Código fuente de la interfaz gráfica e instrucciones de ejecución.
