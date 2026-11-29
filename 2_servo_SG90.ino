#include <Servo.h>        // carga la librería de servos

Servo miServo;            // crea el objeto servo

void setup() {
  miServo.attach(9);      // el servo está en el pin 9
  Serial.begin(9600);     // abre la comunicación con la PC
  Serial.println("Servo iniciado");
}

void loop() {
  miServo.write(10);                  // casi el extremo, sin forzar
  Serial.println("Angulo: 10 grados");
  delay(7000);                        // espera 3 segundos

  miServo.write(90);                  // centro
  Serial.println("Angulo: 90 grados");
  delay(7000);

  miServo.write(180);                 // casi el otro extremo, sin forzar
  Serial.println("Angulo: 170 grados");
  delay(7000);
}
