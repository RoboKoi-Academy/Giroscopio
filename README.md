# Giroscopio

Libreria de RoboKoi Academy para usar el modulo **MPU6050** de manera simple :p

## Instalacion
Ir a Releases > Giroscopio > Giroscopio.zip, luego
Arduino IDE > Sketch > Incluir biblioteca > Añadir biblioteca .ZIP... y pickear "Giroscopio.zip".

## Conexion (Arduino UNO)
| MPU6050 | Arduino |
|---|---|
| VCC | 5V |
| GND | GND |
| SDA | SDA |
| SCL | SCL |

## Funciones
| Funcion | Que hace |
|---|---|
| `giro.begin()` | Enciende y calibra. Deja el sensor quieto y plano 1 segundo. Devuelve `false` si no lo encuentra. |
| `giro.angulo_x()` | Inclinacion hacia los lados, en grados (plano = 0). |
| `giro.angulo_y()` | Inclinacion hacia adelante/atras, en grados. |
| `giro.inclinado(30)` | `true` si esta inclinado mas de 30 grados. |
| `giro.sacudido()` | `true` si lo sacuden o golpean. |
| `giro.giro_z()` | Que tan rapido gira como trompo, en grados por segundo. |
| `giro.aceleracion_x()` / `_y()` / `_z()` | Aceleracion en m/s². Quieto y plano: X = 0, Y = 0, Z = 9.8. |
| `giro.calibrar()` | Recalibra (sensor quieto y plano). |

## Ejemplos
Archivo > Ejemplos > Giroscopio: `VerAngulos`, `VerAceleraciones`.
