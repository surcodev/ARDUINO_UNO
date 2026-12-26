/*
  Prueba de pantalla OLED 0.96" 128x64  (SSD1306 / SSD1315) por I2C
  Arduino Nano

  Conexiones (4 pines):
    GND -> GND
    VCC -> 5V   (estas placas llevan regulador, aguantan 3.3V y 5V)
    SCL -> A5
    SDA -> A4

  Librerias necesarias (Gestor de Librerias):
    "Adafruit SSD1306"   y   "Adafruit GFX Library"

  Si no aparece nada, cambia DIRECCION_OLED de 0x3C a 0x3D.
  El SSD1315 es compatible con la libreria del SSD1306.
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
// Adafruit SSD1306 (Adafruit) 2.5.18

#include <Adafruit_SSD1306.h>

#define ANCHO 128
#define ALTO   64
#define OLED_RESET     -1      // estas placas no tienen pin de reset
#define DIRECCION_OLED 0x3C    // cambia a 0x3D si el escaner lo indica

Adafruit_SSD1306 display(ANCHO, ALTO, &Wire, OLED_RESET);

int contador = 0;

void setup() {
  Serial.begin(9600);
  Wire.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, DIRECCION_OLED)) {
    Serial.println(F("ERROR: no responde la OLED. Revisa cables y direccion."));
    for (;;);   // se queda aqui a proposito
  }

  Serial.println(F("OLED lista"));

  display.clearDisplay();
  display.display();

  // --- Paso 1: todos los pixeles encendidos (detecta zonas muertas) ---
  display.fillScreen(SSD1306_WHITE);
  display.display();
  delay(1500);

  // --- Paso 2: texto en dos tamanos ---
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(0, 0);
  display.println(F("OLED OK"));

  display.setTextSize(1);
  display.setCursor(0, 24);
  display.println(F("128 x 64 pixeles"));
  display.println(F("SSD1306 / SSD1315"));
  display.print(F("Direccion: 0x"));
  display.println(DIRECCION_OLED, HEX);

  display.display();
  delay(2500);

  // --- Paso 3: figuras geometricas (comprueba los bordes) ---
  display.clearDisplay();
  display.drawRect(0, 0, 128, 64, SSD1306_WHITE);        // marco completo
  display.drawCircle(32, 32, 20, SSD1306_WHITE);
  display.fillCircle(96, 32, 12, SSD1306_WHITE);
  display.drawLine(0, 0, 127, 63, SSD1306_WHITE);
  display.display();
  delay(2500);
}

void loop() {
  // Contador en vivo: confirma que la pantalla se refresca bien
  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(F("Contador:"));

  display.setTextSize(3);
  display.setCursor(0, 20);
  display.println(contador);

  display.setTextSize(1);
  display.setCursor(0, 54);
  display.print(F("Tiempo: "));
  display.print(millis() / 1000);
  display.print(F(" s"));

  display.display();

  Serial.print(F("Contador: "));
  Serial.println(contador);

  contador++;
  delay(1000);
}
