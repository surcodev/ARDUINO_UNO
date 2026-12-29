/*
  3 servos SG90 girando 90 grados a la vez, cada 3 segundos
  ---------------------------------------------------------

  Los tres servos se mueven juntos: van a 0 grados, esperan 3 segundos,
  giran a 90 grados, esperan 3 segundos, y así indefinidamente.

  Conexiones:
    D9  -> cable naranja del servo 1 (señal)
    D10 -> cable naranja del servo 2 (señal)
    D11 -> cable naranja del servo 3 (señal)

    Cables rojos    de los 3 servos -> +5V de la alimentación de servos
    Cables marrones de los 3 servos -> GND de la alimentación de servos
    GND del Nano                    -> GND de la alimentación  (masa común)

  Nota: la librería Servo usa el Timer1, así que analogWrite()
  deja de funcionar en los pines 9 y 10 mientras este código corre.
*/

#include <Servo.h>

Servo servo1;
Servo servo2;
Servo servo3;

const int PIN_SERVO_1 = 9;
const int PIN_SERVO_2 = 10;
const int PIN_SERVO_3 = 11;

// Las dos posiciones entre las que alternan los servos.
const int POSICION_A = 0;
const int POSICION_B = 90;

// Tiempo de espera en cada posición, en milisegundos.
const unsigned long PAUSA = 3000;

void setup() {
  servo1.attach(PIN_SERVO_1);
  servo2.attach(PIN_SERVO_2);
  servo3.attach(PIN_SERVO_3);

  // Posición de partida.
  moverTodos(POSICION_A);
  delay(PAUSA);
}

void loop() {
  moverTodos(POSICION_B);
  delay(PAUSA);

  moverTodos(POSICION_A);
  delay(PAUSA);
}

// Envía el mismo ángulo a los tres servos al mismo tiempo.
void moverTodos(int angulo) {
  servo1.write(angulo);
  servo2.write(angulo);
  servo3.write(angulo);
}
