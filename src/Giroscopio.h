#ifndef GIROSCOPIO_H
#define GIROSCOPIO_H

#include <Arduino.h>
#include <Wire.h>

class Giroscopio{
  public:
    //Enciende el sensor y lo calibra. Deja el sensor QUIETO y PLANO por 1 segundo.
    //Devuelve true si encontro el sensor, false si hay un problema de cables.
    bool begin(uint8_t direccion = 0x68);

    //Vuelve a calibrar (deja el sensor quieto y plano 1 seg).
    void calibrar();

    //Inclinacion hacia los lados (eje X), en grados. Plano = 0.
    float angulo_x();

    //Inclinacion hacia adelante y atras (eje Y), en grados. Plano = 0.
    float angulo_y();

    //true si esta inclinado mas de "grados" hacia cualquier lado.
    bool inclinado(float grados = 30);

    //true si lo estan sacudiendo o golpeando.
    bool sacudido();

    //Que tan rapido gira sobre si mismo (como un trompo), en grados por segundo.
    float giro_z();

    //Aceleracion en cada eje, en metros por segundo al cuadrado (m/s^2).
    //Quieto y plano: X = 0, Y = 0, Z = 9.8 (gravedad de la Tierra).
    float aceleracion_x();
    float aceleracion_y();
    float aceleracion_z();

    //Lee el sensor y actualiza los angulos. Las funciones ya lo llaman solas.
    //Puedes llamarla mas seguido si tu loop() es lentito o tiene muchas cosas
    void actualizar();

  private:
    uint8_t _dir = 0x68;
    bool _listo = false;
    float _ax = 0, _ay = 0, _az = 1;      //aceleracion en g
    float _gx = 0, _gy = 0, _gz = 0;      //giro en grados/segundo
    float _offX = 0, _offY = 0, _offZ = 0;      // error del giroscopio
    float _offAx = 0, _offAy = 0, _offAz = 0;   //error del acelerometro
    float _angX = 0, _angY = 0;
    unsigned long _ultimo = 0;

    bool leerRaw();
    void escribir(uint8_t reg, uint8_t valor);
};

#endif
