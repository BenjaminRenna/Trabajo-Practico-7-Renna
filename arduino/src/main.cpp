#include <Arduino.h>
//Conexion con procesing
//sudo socat pty,link=/dev/ttyUSB10,raw,echo=0,mode=666 tcp:localhost:4000


// Pines de Entradas (Pulsadores a GND)
const int pinE1 = 2;
const int pinE2 = 3;

// Pines de Salidas (LEDs con resistencia de 220/330 ohm a GND)
const int pinL1 = 8;
const int pinL2 = 9;

// Estados actuales
int estadoE1 = 0;
int estadoE2 = 0;
int ultimoE1 = 0;
int ultimoE2 = 0;

bool estadoL1 = false;
bool estadoL2 = false;

// Variables para evitar errores al presionar el boton
unsigned long ultimoTiempoBoton1 = 0;
unsigned long ultimoTiempoBoton2 = 0;
const unsigned long delayDeBoton = 50;

void enviarEstados(void);

void setup() {
  Serial.begin(9600);

  pinMode(pinE1, INPUT_PULLUP);
  pinMode(pinE2, INPUT_PULLUP);

  pinMode(pinL1, OUTPUT);
  pinMode(pinL2, OUTPUT);

  digitalWrite(pinL1, LOW);
  digitalWrite(pinL2, LOW);

  // Enviar estado inicial a Processing
  enviarEstados();
}

void loop() {
  bool huboCambio = false;

  //Invertimos la lectura por el PULLUP
  int lecturaE1 = !digitalRead(pinE1);
  int lecturaE2 = !digitalRead(pinE2);

  // Detecto si se preciona el boton
  if (lecturaE1 != ultimoE1) {
    //Compruebo que paso el tiempo suficiente para evitar rebotes del boton
    //Si el tiempo actual - el ultimo tiempo del boton es mayor al deley actualizo
    if ((millis() - ultimoTiempoBoton1) > delayDeBoton) {
      estadoE1 = lecturaE1;
      //Luego aca registro el cambio
      if (estadoE1 == HIGH) {
        estadoL1 = !estadoL1;
        digitalWrite(pinL1, estadoL1);
      }
      //hubo cambio es verdadero esto sirve para despues enviar los estados al procesing
      huboCambio = true;
      ultimoTiempoBoton1 = millis();
    }
    ultimoE1 = lecturaE1;
  }

  //el mismo procedimiento para el segundo boton
  if (lecturaE2 != ultimoE2) {
    if ((millis() - ultimoTiempoBoton2) > delayDeBoton) {
      estadoE2 = lecturaE2;
      if (estadoE2 == HIGH) {
        estadoL2 = !estadoL2;
        digitalWrite(pinL2, estadoL2);
      }
      huboCambio = true;
      ultimoTiempoBoton2 = millis();
    }
    ultimoE2 = lecturaE2;
  }

  // aca leemos con la conexion serial los datos que nos envia processing, si es 1 o 2 cambiamos el estado de los leds
  if (Serial.available() > 0) {
    char cmd = Serial.read();
    if (cmd == '1') {
      estadoL1 = !estadoL1;
      digitalWrite(pinL1, estadoL1);
      huboCambio = true;
    } else if (cmd == '2') {
      estadoL2 = !estadoL2;
      digitalWrite(pinL2, estadoL2);
      huboCambio = true;
    }
  }

  // 3. Si cambió algo (entrada o salida), actualizamos Processing
  if (huboCambio) {
    enviarEstados();
  }
}
//enviamos cada cambio
void enviarEstados() {
  Serial.print(estadoE1);
  Serial.print(",");
  Serial.print(estadoE2);
  Serial.print(",");
  Serial.print(estadoL1 ? 1 : 0);
  Serial.print(",");
  Serial.println(estadoL2 ? 1 : 0);
} //BOCA ES GRANDE POR SU GENTE