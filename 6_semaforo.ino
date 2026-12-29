/*
  Semáforo con Arduino Uno
  ------------------------
  Tres LEDs con una resistencia de 330 ohmios cada uno.

  Conexiones:
    pin 10 -> 330 ohm -> ánodo LED rojo     -> cátodo a GND
    pin  9 -> 330 ohm -> ánodo LED amarillo -> cátodo a GND
    pin  8 -> 330 ohm -> ánodo LED verde    -> cátodo a GND

  El ánodo es la patita larga del LED.
*/

const int LED_ROJO     = 10;
const int LED_AMARILLO = 9;
const int LED_VERDE    = 8;

// Duraciones en milisegundos (1000 ms = 1 segundo).
// Cambia estos números para ajustar el ritmo del semáforo.
const unsigned long TIEMPO_ROJO     = 5000;
const unsigned long TIEMPO_VERDE    = 4000;
const unsigned long TIEMPO_AMARILLO = 1500;

void setup() {
  pinMode(LED_ROJO,     OUTPUT);
  pinMode(LED_AMARILLO, OUTPUT);
  pinMode(LED_VERDE,    OUTPUT);
}

void loop() {
  // Rojo: detenerse
  encender(LED_ROJO);
  delay(TIEMPO_ROJO);

  // Verde: avanzar
  encender(LED_VERDE);
  delay(TIEMPO_VERDE);

  // Amarillo: precaución
  encender(LED_AMARILLO);
  delay(TIEMPO_AMARILLO);
}

// Apaga los tres LEDs y enciende solamente el que se le indica.
void encender(int led) {
  digitalWrite(LED_ROJO,     LOW);
  digitalWrite(LED_AMARILLO, LOW);
  digitalWrite(LED_VERDE,    LOW);
  digitalWrite(led, HIGH);
}
