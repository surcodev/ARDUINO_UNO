/*
 * esp32_wifi_scan_antena.ino  (v4 - escaneo bloqueante bajo demanda)
 * -------------------------------------------------------------
 * Escaner de redes WiFi 2.4 GHz para ESP32.
 * El escaneo se dispara desde el monitor serie, no es automatico.
 *
 * Monitor serie a 115200 baudios.
 *
 * Comandos (letra + Enter):
 *   r   escanear ahora
 *   a   modo automatico cada 3 s on/off  (util para probar la antena)
 *   d   detalles on/off (BSSID, cifrado, min/prom/max)
 *   h   incluir redes ocultas on/off
 *   c   borrar estadisticas acumuladas
 *   w   reiniciar la radio WiFi (si algo se traba)
 *   ?   ver el menu
 */

#include <WiFi.h>

// ---------------- Configuración ----------------
static const uint32_t INTERVALO_AUTO_MS = 3000;  // periodo del modo automatico
static const int      MAX_APS   = 48;            // tamaño de la tabla de históricos
static const int      MAX_FILAS = 20;            // redes a mostrar por escaneo
static const char*    SSID_FOCO = "";            // p.ej. "MiRouter" para seguir solo una red

// ---------------- Estado interno ----------------
struct ApStats {
  char     bssid[18];
  int8_t   minimo;
  int8_t   maximo;
  int32_t  suma;
  uint16_t vistas;
};

static ApStats  tabla[MAX_APS];
static int      numAps = 0;
static uint32_t ultimoEscaneo = 0;
static uint32_t ciclo = 0;
static bool     automatico = false;
static bool     detalles   = false;
static bool     verOcultas = false;

// ---------------- Utilidades ----------------
const char* nombreCifrado(wifi_auth_mode_t t) {
  switch (t) {
    case WIFI_AUTH_OPEN:          return "ABIERTA";
    case WIFI_AUTH_WEP:           return "WEP";
    case WIFI_AUTH_WPA_PSK:       return "WPA";
    case WIFI_AUTH_WPA2_PSK:      return "WPA2";
    case WIFI_AUTH_WPA_WPA2_PSK:  return "WPA/WPA2";
    case WIFI_AUTH_WPA3_PSK:      return "WPA3";
    case WIFI_AUTH_WPA2_WPA3_PSK: return "WPA2/3";
    default:                      return "OTRO";
  }
}

int calidad(int rssi) {
  if (rssi <= -100) return 0;
  if (rssi >= -50)  return 100;
  return 2 * (rssi + 100);
}

void barra(int rssi, char* out, size_t n) {
  const int ancho = 14;
  int llenos = (calidad(rssi) * ancho) / 100;
  size_t i = 0;
  for (int k = 0; k < ancho && i + 1 < n; k++) out[i++] = (k < llenos) ? '#' : '.';
  out[i] = '\0';
}

int buscarAp(const char* bssid) {
  for (int i = 0; i < numAps; i++)
    if (strcmp(tabla[i].bssid, bssid) == 0) return i;
  return -1;
}

int registrar(const char* bssid, int rssi) {
  int i = buscarAp(bssid);
  if (i < 0) {
    if (numAps >= MAX_APS) return -1;
    i = numAps++;
    memset(&tabla[i], 0, sizeof(ApStats));
    strncpy(tabla[i].bssid, bssid, sizeof(tabla[i].bssid) - 1);
    tabla[i].minimo = 0;
    tabla[i].maximo = -127;
  }
  tabla[i].suma += rssi;
  tabla[i].vistas++;
  if (rssi < tabla[i].minimo) tabla[i].minimo = rssi;
  if (rssi > tabla[i].maximo) tabla[i].maximo = rssi;
  return i;
}

void menu() {
  Serial.println(F("  r=escanear  a=auto 3s  d=detalles  h=ocultas  c=borrar stats  w=reset wifi  ?=menu"));
}

void iniciarRadio() {
  WiFi.persistent(false);
  WiFi.mode(WIFI_OFF);
  delay(100);
  WiFi.mode(WIFI_STA);        // modo estacion
  WiFi.disconnect(false);     // false = NO apagar la radio
  delay(300);                 // dar tiempo a que esp_wifi_start() termine
}

// ---------------- Impresión ----------------
void imprimirResultados(int n) {
  ciclo++;

  int idx[64];
  int total = (n > 64) ? 64 : n;
  for (int i = 0; i < total; i++) idx[i] = i;
  for (int i = 0; i < total - 1; i++)
    for (int j = 0; j < total - 1 - i; j++)
      if (WiFi.RSSI(idx[j]) < WiFi.RSSI(idx[j + 1])) {
        int t = idx[j]; idx[j] = idx[j + 1]; idx[j + 1] = t;
      }

  Serial.printf("\n[%lu]  %.0fs  %d redes\n",
                (unsigned long)ciclo, millis() / 1000.0, n);
  Serial.println(F(" RSSI  Ch  Senal           SSID"));
  Serial.println(F(" ----  --  --------------  --------------------"));

  int mostradas = 0;
  for (int k = 0; k < total && mostradas < MAX_FILAS; k++) {
    int i = idx[k];
    String ssid = WiFi.SSID(i);
    if (ssid.length() == 0) ssid = "(oculta)";
    if (strlen(SSID_FOCO) > 0 && ssid != SSID_FOCO) continue;

    int  rssi = WiFi.RSSI(i);
    char b[20];
    barra(rssi, b, sizeof(b));

    String bssid = WiFi.BSSIDstr(i);
    int s = registrar(bssid.c_str(), rssi);

    Serial.printf(" %4d  %2d  %s  %s\n", rssi, WiFi.channel(i), b, ssid.c_str());

    if (detalles && s >= 0) {
      int prom = tabla[s].vistas ? tabla[s].suma / tabla[s].vistas : rssi;
      Serial.printf("       %s  %-8s  min %d / prom %d / max %d  (%u muestras)\n",
                    bssid.c_str(), nombreCifrado(WiFi.encryptionType(i)),
                    tabla[s].minimo, prom, tabla[s].maximo, tabla[s].vistas);
    }
    mostradas++;
  }

  if (n == 0)                   Serial.println(F("  (ninguna red detectada)"));
  else if (total > mostradas)   Serial.printf("  ... y %d mas (sube MAX_FILAS)\n", total - mostradas);
}

// ---------------- Escaneo ----------------
void escanear() {
  Serial.println(F("\nEscaneando... (unos 3 s)"));

  WiFi.scanDelete();                               // limpia resultados previos
  int n = WiFi.scanNetworks(false, verOcultas);    // false = BLOQUEANTE

  if (n < 0) {                                     // reintento con la radio reiniciada
    Serial.println(F("  (primer intento fallido, reiniciando radio...)"));
    iniciarRadio();
    n = WiFi.scanNetworks(false, verOcultas);
  }

  if (n < 0) {
    Serial.println(F("  !! El escaneo fallo dos veces."));
    Serial.println(F("     Casi siempre es alimentacion: prueba otro cable USB de datos,"));
    Serial.println(F("     corto, en un puerto trasero de la PC (no un hub)."));
  } else {
    imprimirResultados(n);
  }

  WiFi.scanDelete();
  ultimoEscaneo = millis();
  if (!automatico) Serial.println(F("\n-> r + Enter para escanear de nuevo"));
}

// ---------------- Setup / loop ----------------
void setup() {
  Serial.begin(115200);
  delay(500);

  iniciarRadio();

  Serial.println();
  Serial.println(F("=============================================="));
  Serial.println(F(" ESP32 - Escaner WiFi 2.4 GHz (bajo demanda)"));
  Serial.printf (" Chip : %s rev %d\n", ESP.getChipModel(), ESP.getChipRevision());
  Serial.print  (F(" MAC  : ")); Serial.println(WiFi.macAddress());
  Serial.println(F("=============================================="));
  menu();

  escanear();                 // un primer escaneo al arrancar
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();
    switch (c) {
      case 'r': case 'R':
        escanear();
        break;

      case 'a': case 'A':
        automatico = !automatico;
        Serial.printf("\n>> Modo automatico: %s\n", automatico ? "ON (cada 3 s)" : "OFF");
        if (automatico) escanear();
        break;

      case 'd': case 'D':
        detalles = !detalles;
        Serial.printf("\n>> Detalles: %s\n", detalles ? "ON" : "OFF");
        break;

      case 'h': case 'H':
        verOcultas = !verOcultas;
        Serial.printf("\n>> Redes ocultas: %s\n", verOcultas ? "ON" : "OFF");
        break;

      case 'c': case 'C':
        numAps = 0; ciclo = 0; memset(tabla, 0, sizeof(tabla));
        Serial.println(F("\n>> Estadisticas borradas."));
        break;

      case 'w': case 'W':
        Serial.println(F("\n>> Reiniciando radio WiFi..."));
        iniciarRadio();
        Serial.println(F(">> Listo."));
        break;

      case '?':
        Serial.println();
        menu();
        break;

      default:
        break;   // ignora \r, \n y cualquier otra tecla
    }
  }

  if (automatico && millis() - ultimoEscaneo >= INTERVALO_AUTO_MS) {
    escanear();
  }
}
