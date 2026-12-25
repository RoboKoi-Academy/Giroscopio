#include "Giroscopio.h"
#include <math.h>

static const float RAD_A_GRADOS = 57.2957795f;
static const float TAU = 0.5f;            //tiempo de suavizado
static const float G_A_MS2 = 9.80665f;    //1 g en m/s^2

void Giroscopio::escribir(uint8_t reg, uint8_t valor){
  Wire.beginTransmission(_dir);
  Wire.write(reg);
  Wire.write(valor);
  Wire.endTransmission();
}

bool Giroscopio::begin(uint8_t direccion){
  _dir = direccion;
  Wire.begin();
  #if defined(WIRE_HAS_TIMEOUT)
    Wire.setWireTimeout(3000, true); //No quedarse pegado si falla un cable
  #endif

  Wire.beginTransmission(_dir);
  if (Wire.endTransmission() != 0) {     
    _listo = false;
    return false;
  }

  escribir(0x6B, 0x00);   //Wakey wakey
  escribir(0x1A, 0x03);   //Filtro interno
  escribir(0x1B, 0x00);   //Giroscopio: +-250 grados/s
  escribir(0x1C, 0x00);   //Acelerometro: +-2 g
  delay(100);

  _listo = true;
  calibrar();
  return true;
}

bool Giroscopio::leerRaw(){
  if (!_listo) return false;

  Wire.beginTransmission(_dir);
  Wire.write(0x3B);                       
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(_dir, (uint8_t)14) != 14) return false;

  int16_t d[7];
  for (int i = 0; i < 7; i++){
    int16_t alto = Wire.read();
    int16_t bajo = Wire.read();
    d[i] = (int16_t)((alto << 8) | bajo);
  }

  _ax = d[0] / 16384.0f - _offAx;         
  _ay = d[1] / 16384.0f - _offAy;
  _az = d[2] / 16384.0f - _offAz;

  _gx = d[4] / 131.0f - _offX;           
  _gy = d[5] / 131.0f - _offY;
  _gz = d[6] / 131.0f - _offZ;
  return true;
}

void Giroscopio::calibrar(){
  if (!_listo) return;
  float sx = 0, sy = 0, sz = 0;           
  float sax = 0, say = 0, saz = 0;        
  int n = 0;
  float ox = _offX, oy = _offY, oz = _offZ;
  float oax = _offAx, oay = _offAy, oaz = _offAz;
  _offX = _offY = _offZ = 0;
  _offAx = _offAy = _offAz = 0;

  for(int i = 0; i < 200; i++){
    if (leerRaw()){
      sx += _gx; sy += _gy; sz += _gz;
      sax += _ax; say += _ay; saz += _az;
      n++;
    }
    delay(5);
  }

  if (n > 0){
    //Obtener offsets de fabrica
    _offX = sx / n; _offY = sy / n; _offZ = sz / n;
    _offAx = sax / n; _offAy = say / n; _offAz = saz / n - 1.0f;
  } 
  else{
    _offX = ox; _offY = oy; _offZ = oz;
    _offAx = oax; _offAy = oay; _offAz = oaz;
  }

  //Partir con el angulo que marca el acelerometro
  if (leerRaw()){
    _angX = atan2(_ay, _az) * RAD_A_GRADOS;
    _angY = atan2(-_ax, sqrt(_ay * _ay + _az * _az)) * RAD_A_GRADOS;
  }
  _ultimo = micros();
}

void Giroscopio::actualizar(){
  if (!leerRaw()) return;

  unsigned long ahora = micros();
  float dt = (ahora - _ultimo) / 1000000.0f;
  _ultimo = ahora;
  if (dt <= 0 || dt > 1.0f) dt = 0.01f;

  //Angulo segun la gravedad
  float accX = atan2(_ay, _az) * RAD_A_GRADOS;
  float accY = atan2(-_ax, sqrt(_ay * _ay + _az * _az)) * RAD_A_GRADOS;

  //filtro complementario
  float alfa = TAU / (TAU + dt);
  _angX = alfa * (_angX + _gx * dt) + (1 - alfa) * accX;
  _angY = alfa * (_angY + _gy * dt) + (1 - alfa) * accY;
}

float Giroscopio::angulo_x(){ actualizar(); return _angX; }
float Giroscopio::angulo_y(){ actualizar(); return _angY; }

bool Giroscopio::inclinado(float grados){
  actualizar();
  return fabs(_angX) > grados || fabs(_angY) > grados;
}

bool Giroscopio::sacudido(){
  actualizar();
  float total = sqrt(_ax * _ax + _ay * _ay + _az * _az); 
  return fabs(total - 1.0f) > 0.6f;
}

float Giroscopio::giro_z(){ actualizar(); return _gz; }

float Giroscopio::aceleracion_x(){ actualizar(); return _ax * G_A_MS2; }
float Giroscopio::aceleracion_y(){ actualizar(); return _ay * G_A_MS2; }
float Giroscopio::aceleracion_z(){ actualizar(); return _az * G_A_MS2; }
