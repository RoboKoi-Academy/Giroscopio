//Muestra los angulos en el Monitor Serial (o en el Serial Plotter).
#include <Giroscopio.h>

Giroscopio giro;

void setup(){
  Serial.begin(9600);
  Serial.println("Deja el sensor quieto...");
  if(!giro.begin()){
    Serial.println("No encuentro el sensor. Revisa los cables :c");
    while(true){}
  }
  Serial.println("Sensor calibrado y listo para usarse!");
}

void loop(){
  Serial.print("X: ");
  Serial.print(giro.angulo_x());
  Serial.print("   Y: ");
  Serial.println(giro.angulo_y());
  delay(50);
}
