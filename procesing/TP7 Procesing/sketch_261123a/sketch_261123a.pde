import processing.serial.*;

Serial puerto;

// Estados recibidos desde Arduino
int e1 = 0;
int e2 = 0;
int l1 = 0;
int l2 = 0;

// Coordenadas y tamaños de los elementos gráficos
float xE1 = 280, yE = 110, wRect = 90, hRect = 55;
float xE2 = 430;

float xL1 = 325, yL = 250, diamCirc = 75;
float xL2 = 475;

void setup() {
  size(600, 360);
  
  // Muestra los puertos disponibles en la consola para verificar el índice
  printArray(Serial.list());
  
  
  puerto = new Serial(this, "/dev/ttyUSB10", 9600);
  puerto.bufferUntil('\n');
  
  textAlign(CENTER, CENTER);
  textSize(20);
}

void draw() {
 //Selecciono color de fondo negro
  background(0);
//Selecciono el color de los bordes
  stroke(0,255,0);
//Elijo el ancho de los bordes
  strokeWeight(1);

  //elijo los colores para la entrada
  fill(0);
  rect(70, yE, 140, hRect);
  fill(0,255,0);
  text("Entradas", 70 + 70, yE + hRect / 2);

  // --- Cuadro E1 ---
  //Uso ? que es un IF pero mas corto, y lo comparo con e1 que recibo de arduino
  fill(e1 == 1 ? color(255, 0, 0) : color(0));
  rect(xE1, yE, wRect, hRect);
  //color del texto
  fill(0,255,0);
  text("E1", xE1 + wRect / 2, yE + hRect / 2);

  // --- Cuadro E2 ---
  //Repito el procedimiento anterior
  fill(e2 == 1 ? color(255, 0, 0) : color(0));
  rect(xE2, yE, wRect, hRect);
  fill(0,255,0);
  text("E2", xE2 + wRect / 2, yE + hRect / 2);

  // --- Etiqueta "Salidas" ---
  fill(0);
  rect(70, yL - hRect / 2, 140, hRect);
  fill(0,255,0);
  text("Salidas", 70 + 70, yL);

  // Círculo L1
  fill(l1 == 1 ? color(0,0,255) : color(0));
  ellipse(xL1, yL, diamCirc, diamCirc);
  fill(0,255,0);
  text("L1", xL1, yL);

  // --- Círculo L2 (clickeable) ---
  fill(l2 == 1 ? color(0,0,255) : color(0));
  ellipse(xL2, yL, diamCirc, diamCirc);
  fill(0,255,0);
  text("L2", xL2, yL);
}

// Detección de clic del mouse sobre L1 y L2
void mousePressed() {
  //Compruebo si presiono el L1 o L2 con dist y el radio del circulo
  if (dist(mouseX, mouseY, xL1, yL) <= diamCirc / 2) {
    puerto.write('1');
  } else if (dist(mouseX, mouseY, xL2, yL) <= diamCirc / 2) {
    puerto.write('2');
  }
}

// Recepción de datos desde Arduino
void serialEvent(Serial p) {
  //Le pido que lea hasta \n
  String datos = p.readStringUntil('\n');
  //Compruebo si los datos son distintos de null
  if (datos != null) {
   //uso trim para limpiar los /n y /r que manda arduino
    datos = trim(datos);
    //split sirve para "empaquetar" los datos en un arreglo int[]
    int[] valores = int(split(datos, ','));
    if (valores.length == 4) {
      e1 = valores[0];
      e2 = valores[1];
      l1 = valores[2];
      l2 = valores[3];
    }
  }
}
