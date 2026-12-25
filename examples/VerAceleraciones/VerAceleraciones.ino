#include <Giroscopio.h>

Giroscopio giro;

void setup(){
  Serial.begin(9600);
  giro.begin(); //Dejar el sensor quieto 1 segundo (calibracion)
}

void loop(){
  //Leer aceleraciones (en m/s²)
  float ax = giro.aceleracion_x();
  float ay = giro.aceleracion_y();
  float az = giro.aceleracion_z();

  //Imprimir
  Serial.println("Aceleración X: " + String(ax) + " m/s²");
  Serial.println("Aceleración Y: " + String(ay) + " m/s²");
  Serial.println("Aceleración Z: " + String(az) + " m/s²");
  Serial.println("---------------"); //separador
  delay(250);
}
