// Contador de 1 a 10 para shield TFT 3.5" ILI9486
// Librerias: MCUFRIEND_kbv + Adafruit GFX 1.11.11

#include <MCUFRIEND_kbv.h>
MCUFRIEND_kbv tft;

#define NEGRO    0x0000
#define BLANCO   0xFFFF
#define AMARILLO 0xFFE0
#define CIAN     0x07FF

// Zona rectangular donde vive el numero
#define NUM_X 140
#define NUM_Y 110
#define NUM_W 200
#define NUM_H 120

void setup() {
  Serial.begin(9600);

  uint16_t ID = tft.readID();
  Serial.print("ID = 0x");
  Serial.println(ID, HEX);
  if (ID == 0x0000 || ID == 0xFFFF || ID == 0xD3D3) ID = 0x9486;

  tft.begin(ID);
  tft.setRotation(1);        // horizontal: 480 x 320
  tft.fillScreen(NEGRO);

  dibujarFondo();            // se dibuja UNA sola vez
}

void dibujarFondo() {
  tft.setTextColor(CIAN);
  tft.setTextSize(3);
  tft.setCursor(168, 40);
  tft.print("CONTADOR");

  tft.drawRect(NUM_X - 10, NUM_Y - 10, NUM_W + 20, NUM_H + 20, BLANCO);

  tft.setTextColor(BLANCO);
  tft.setTextSize(2);
  tft.setCursor(186, 270);
  tft.print("de 1 a 10");
}

void mostrarNumero(int n) {
  // Borra solo el rectangulo del numero, no la pantalla entera
  tft.fillRect(NUM_X, NUM_Y, NUM_W, NUM_H, NEGRO);

  tft.setTextColor(AMARILLO);
  tft.setTextSize(12);                      // cada digito: 72 x 96 px

  int ancho = (n < 10) ? 72 : 144;          // centrado segun cantidad de digitos
  tft.setCursor(NUM_X + (NUM_W - ancho) / 2, NUM_Y + 12);
  tft.print(n);
}

void loop() {
  for (int i = 1; i <= 10; i++) {
    mostrarNumero(i);
    Serial.println(i);
    delay(1000);
  }
  delay(1000);                 // pausa antes de reiniciar el ciclo
}
