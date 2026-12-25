/*
 * - PROCESSOR: ATMEGA328
  Arduino Nano + PCA9685 - un servo SG90 en el canal 15
  Movimiento: avanza 45 grados cada 2 segundos (0, 45, 90, 135, 180 y vuelve a 0)

  Conexiones: GND-GND, 5V-VCC, A4-SDA, A5-SCL
              + puente de VCC a V+ en la propia placa

  Libreria: "Adafruit PWM Servo Driver Library"
*/

#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(0x40);

// Rango de pulso del servo en "ticks". Ajusta si tu servo no llega a los extremos.
#define SERVO_MIN 150
#define SERVO_MAX 600

const uint8_t CANAL = 15;   // salida 15 del PCA9685 (la ultima de las 16)
const int PASO = 45;        // grados que avanza en cada movimiento
const int ESPERA = 2000;    // milisegundos entre movimiento y movimiento

int angulo = 0;

void setup() {
  Serial.begin(9600);
  Wire.begin();

  pwm.begin();
  pwm.setOscillatorFrequency(27000000);
  pwm.setPWMFreq(50);

  delay(10);
  Serial.println(F("PCA9685 listo"));
}

// Mueve un servo a un angulo de 0 a 180 grados
void moverServo(uint8_t canal, int grados) {
  grados = constrain(grados, 0, 180);
  int pulso = map(grados, 0, 180, SERVO_MIN, SERVO_MAX);
  pwm.setPWM(canal, 0, pulso);
}

void loop() {
  moverServo(CANAL, angulo);

  Serial.print(F("Angulo: "));
  Serial.println(angulo);

  delay(ESPERA);

  angulo += PASO;
  if (angulo > 180) {
    angulo = 0;   // llego al final, regresa al inicio
  }
}
