/*
 * Volti (Page turner) - pedal Bluetooth para pasar páginas de partituras
 * Volti (Page turner) - Bluetooth foot pedal to turn sheet-music pages
 *
 * Placa / Board: ESP32 (Arduino core >= 3.3.7)
 * Librerías / Libraries:
 *   - U8g2 (olikraus)
 *   - HijelHID_BLEKeyboard (>= 0.5.0) + NimBLE-Arduino (>= 2.3.8)
 *
 * Autor / Author: Néstor Gracia
 * Licencia / License: MIT (ver/see LICENSE)
 */

#define MODO_SIMULACION_WOKWI false

#include <U8g2lib.h>
#if !MODO_SIMULACION_WOKWI
  #include <HijelHID_BLEKeyboard.h>
#endif

// CONFIGURACIÓN

// Pedales
const int PIN_PEDAL_IZQ = 25;
const int PIN_PEDAL_DER = 26;

// LEDs (brillo PWM 0-255; el azul más bajo porque brilla mucho)
const int PIN_LED_BT        = 27;
const int PIN_LED_ESTADO    = 14;
const int BRILLO_LED_BT     = 35;
const int BRILLO_LED_ESTADO = 120;
// false: LED conectado pin -> resistencia -> LED -> GND (lo normal)
// true:  LED conectado 3.3V -> resistencia -> LED -> pin
const bool LED_ESTADO_ACTIVO_EN_LOW = false;
const int FREC_PWM_LED      = 5000;
const int RES_PWM_LED       = 8;

// OLED SH1106 128x64 SPI (7 pines: GND VCC SCL SDA RES DC CS)
// Si tu pantalla de 0.96" es SSD1306, cambia el constructor de más abajo.
const int OLED_SCL = 18;  // D0 / CLK
const int OLED_SDA = 23;  // D1 / MOSI
const int OLED_CS  = 5;
const int OLED_DC  = 19;
const int OLED_RES = 21;

// Teclas HID
const uint8_t TECLA_FLECHA_IZQUIERDA = 0x50;
const uint8_t TECLA_FLECHA_DERECHA   = 0x4F;

// Tiempos (ms)
const unsigned long TIEMPO_REBOTE                 = 50;
const unsigned long DURACION_DESTELLO_ESTADO      = 150;
const unsigned long DURACION_REACCION_MS          = 1600;
const unsigned long DURACION_SALUDO_MS            = 2000;
const unsigned long DURACION_TEXTO_EMPAREJADO_MS  = 180000; // 3 minutos
const unsigned long TIEMPO_PARA_PONERSE_TRISTE_MS = 15000;


// OBJETOS

#if MODO_SIMULACION_WOKWI
U8G2_SSD1306_128X64_NONAME_F_HW_I2C display(U8G2_R0, U8X8_PIN_NONE);
#else
U8G2_SH1106_128X64_NONAME_F_4W_SW_SPI display(U8G2_R0, OLED_SCL, OLED_SDA, OLED_CS, OLED_DC, OLED_RES);
HijelHID_BLEKeyboard keyboard("Volti", "Volti", 100);
#endif


// ESTADO

struct Pedal {
  int pin;
  uint8_t tecla;
  const char* nombre;
  const char* mensaje;
  bool estadoAnterior;
  unsigned long ultimoTiempo;
};

Pedal pedalIzq = {PIN_PEDAL_IZQ, TECLA_FLECHA_IZQUIERDA, "IZQUIERDA", "Pedal IZQUIERDO -> FLECHA IZQUIERDA", HIGH, 0};
Pedal pedalDer = {PIN_PEDAL_DER, TECLA_FLECHA_DERECHA,   "DERECHA",   "Pedal DERECHO -> FLECHA DERECHA",     HIGH, 0};

bool conectado  = false;
bool emparejado = false;

unsigned long tiempoParpadeo = 0;        // LED Bluetooth
bool estadoLedBt = false;
unsigned long tiempoDestelloEstado = 0;  // LED de estado
bool destelloEstadoActivo = false;

// Personaje del OLED
enum EmocionCara { CARA_NEUTRAL, CARA_SALUDO, CARA_CURIOSA_IZQ, CARA_CURIOSA_DER, CARA_TRISTE };
enum DireccionMirada { MIRAR_CENTRO, MIRAR_IZQ, MIRAR_DER };

EmocionCara emocionActual = CARA_NEUTRAL;
DireccionMirada miradaActual = MIRAR_CENTRO;

unsigned long tiempoFinReaccion = 0;
unsigned long tiempoFinSaludo = 0;
unsigned long tiempoInicioEmparejado = 0;
unsigned long ultimaPulsacionPedal = 0;
unsigned long tiempoProximoParpadeo = 0;
unsigned long tiempoFinParpadeo = 0;
bool ojosCerradosParpadeo = false;
bool estadoEmparejadoPrevio = false;


// LEDS

void escribirLedBt(bool encendido) {
  ledcWrite(PIN_LED_BT, encendido ? BRILLO_LED_BT : 0);
}

void escribirLedEstado(bool encendido) {
  int nivel = encendido ? BRILLO_LED_ESTADO : 0;
  ledcWrite(PIN_LED_ESTADO, LED_ESTADO_ACTIVO_EN_LOW ? 255 - nivel : nivel);
}


// LÓGICA DEL PERSONAJE

bool esCuriosa(EmocionCara e) {
  return e == CARA_CURIOSA_IZQ || e == CARA_CURIOSA_DER;
}

void registrarPulsacionEnCara(bool izquierda) {
  unsigned long ahora = millis();
  ultimaPulsacionPedal = ahora;
  tiempoFinReaccion = ahora + DURACION_REACCION_MS;
  ojosCerradosParpadeo = false;
  emocionActual = izquierda ? CARA_CURIOSA_IZQ : CARA_CURIOSA_DER;
  miradaActual  = izquierda ? MIRAR_IZQ : MIRAR_DER;
}

void actualizarLogicaCara(unsigned long ahora) {
  if (emparejado && !estadoEmparejadoPrevio) {
    tiempoInicioEmparejado = ahora;
    tiempoFinSaludo = ahora + DURACION_SALUDO_MS;
    ultimaPulsacionPedal = ahora;
    emocionActual = CARA_SALUDO;
    miradaActual = MIRAR_CENTRO;
  }
  estadoEmparejadoPrevio = emparejado;

  // Mirando con interés a un lado: no parpadea
  if (ahora < tiempoFinReaccion && esCuriosa(emocionActual)) {
    ojosCerradosParpadeo = false;
    miradaActual = (emocionActual == CARA_CURIOSA_IZQ) ? MIRAR_IZQ : MIRAR_DER;
    return;
  }

  // Parpadeo
  if (tiempoProximoParpadeo == 0) tiempoProximoParpadeo = ahora + 2600;
  if (!ojosCerradosParpadeo && ahora >= tiempoProximoParpadeo) {
    ojosCerradosParpadeo = true;
    tiempoFinParpadeo = ahora + 130;
    tiempoProximoParpadeo = ahora + random(2400, 4800);
  } else if (ojosCerradosParpadeo && ahora >= tiempoFinParpadeo) {
    ojosCerradosParpadeo = false;
  }

  miradaActual = MIRAR_CENTRO;
  if (!emparejado)                    emocionActual = CARA_NEUTRAL;
  else if (ahora < tiempoFinSaludo)   emocionActual = CARA_SALUDO;
  else if (ahora - ultimaPulsacionPedal >= TIEMPO_PARA_PONERSE_TRISTE_MS) emocionActual = CARA_TRISTE;
  else                                emocionActual = CARA_NEUTRAL;
}

// DIBUJO DEL PERSONAJE

int desplazamientoMirada(DireccionMirada m) {
  return m == MIRAR_IZQ ? -10 : m == MIRAR_DER ? 10 : 0;
}

// Línea doble de (x-ancho, y+a) a (x+ancho, y+b), repetida 1 px más abajo
void lineaDoble(int x, int y, int ancho, int a, int b) {
  display.drawLine(x - ancho, y + a,     x + ancho, y + b);
  display.drawLine(x - ancho, y + a + 1, x + ancho, y + b + 1);
}

void dibujarOjoYCeja(int cx, int cy, bool esIzquierdo, EmocionCara emocion, DireccionMirada mirada, bool cerrado) {
  int x = cx + desplazamientoMirada(mirada);

  // Ceja
  int cejaY = cy - 15;
  if (esCuriosa(emocion)) {
    if (mirada == MIRAR_IZQ) lineaDoble(x, cejaY - 3, 10, -2, 2);
    else                     lineaDoble(x, cejaY - 3, 10, 2, -2);
  } else if (emocion == CARA_SALUDO) {
    if (esIzquierdo) lineaDoble(x, cejaY - 3, 10, 1, -2);
    else             lineaDoble(x, cejaY - 3, 10, -2, 1);
  } else if (emocion == CARA_TRISTE) {
    if (esIzquierdo) lineaDoble(x, cejaY + 1, 10, -3, 3);
    else             lineaDoble(x, cejaY + 1, 10, 3, -3);
  } else {
    lineaDoble(x, cejaY, 9, 0, 0);
  }

  // Ojo
  if (cerrado) {
    lineaDoble(x, cy, 9, 0, 0);
    return;
  }

  if (emocion == CARA_SALUDO && !esIzquierdo) {  // ojo guiñado en forma de ^
    for (int d = 0; d <= 1; d++) {
      display.drawLine(x - 9, cy + 3 + d, x, cy - 5 + d);
      display.drawLine(x, cy - 5 + d, x + 9, cy + 3 + d);
    }
    return;
  }

  int altoOjo = esCuriosa(emocion) ? 16 : 15;
  display.drawRFrame(x - 10, cy - altoOjo / 2, 20, altoOjo, 5);

  int pupilaX = x + (mirada == MIRAR_IZQ ? -4 : mirada == MIRAR_DER ? 4 : 0);
  int pupilaY = cy + (emocion == CARA_TRISTE ? 2 : 0);
  display.drawDisc(pupilaX, pupilaY, 4, U8G2_DRAW_ALL);
  display.setDrawColor(0);
  display.drawPixel(pupilaX - 1, pupilaY - 1);  // brillo de la pupila
  display.setDrawColor(1);
}

void dibujarBoca(EmocionCara emocion, DireccionMirada mirada) {
  int x = 64 + desplazamientoMirada(mirada);
  int y = 53;

  if (esCuriosa(emocion)) {
    display.drawLine(x - 5, y - 1, x, y + 2);
    display.drawLine(x, y + 2, x + 5, y - 1);
  } else if (emocion == CARA_SALUDO) {
    display.drawLine(x - 6, y - 1, x, y + 3);
    display.drawLine(x, y + 3, x + 6, y - 1);
  } else if (emocion == CARA_TRISTE) {
    display.drawLine(x - 5, y + 2, x, y - 1);
    display.drawLine(x, y - 1, x + 5, y + 2);
  } else {
    display.drawLine(x - 4, y, x + 4, y);
  }
}

void renderizarOLED() {
  unsigned long ahora = millis();
  actualizarLogicaCara(ahora);
  display.clearBuffer();

#if !MODO_SIMULACION_WOKWI
  if (!emparejado) {
    display.setFont(u8g2_font_7x14B_tr);
    display.drawStr(0, 36, conectado ? "CONECTANDO" : "BUSCANDO");
    display.sendBuffer();
    return;
  }
#endif

  if (tiempoInicioEmparejado > 0 && ahora - tiempoInicioEmparejado < DURACION_TEXTO_EMPAREJADO_MS) {
    display.setFont(u8g2_font_6x10_tr);
    display.drawStr(0, 9, "EMPAREJADO");
  }

  dibujarOjoYCeja(42, 34, true,  emocionActual, miradaActual, ojosCerradosParpadeo);
  dibujarOjoYCeja(86, 34, false, emocionActual, miradaActual, ojosCerradosParpadeo);
  dibujarBoca(emocionActual, miradaActual);
  display.sendBuffer();
}


// TECLAS Y PEDALES

void enviarTecla(uint8_t codigoTecla, const char* nombre) {
#if MODO_SIMULACION_WOKWI
  Serial.print("Tecla simulada: ");
#else
  if (!keyboard.isPaired()) {
    Serial.println("Aviso: Bluetooth no esta emparejado");
    renderizarOLED();
    return;
  }
  keyboard.tap(codigoTecla);
  Serial.print("Tecla enviada: ");
#endif
  Serial.println(nombre);

  registrarPulsacionEnCara(codigoTecla == TECLA_FLECHA_IZQUIERDA);
  renderizarOLED();
}

void leerPedal(Pedal& p, unsigned long ahora) {
  bool lectura = digitalRead(p.pin);

  if (lectura == LOW && p.estadoAnterior == HIGH && ahora - p.ultimoTiempo > TIEMPO_REBOTE) {
    p.ultimoTiempo = ahora;

    // Destello del LED de estado
    escribirLedEstado(true);
    tiempoDestelloEstado = millis();
    destelloEstadoActivo = true;

    Serial.println(p.mensaje);
    enviarTecla(p.tecla, p.nombre);
  }
  p.estadoAnterior = lectura;
}


// SETUP

void setup() {
  Serial.begin(115200);
  delay(500);

  display.begin();
#if MODO_SIMULACION_WOKWI
  tiempoInicioEmparejado = millis();
  tiempoFinSaludo = millis() + DURACION_SALUDO_MS;
  ultimaPulsacionPedal = millis();
  emocionActual = CARA_SALUDO;
  estadoEmparejadoPrevio = true;
#endif
  renderizarOLED();

  Serial.println();
  Serial.println("--- INICIANDO PEDAL BLUETOOTH ---");

  pinMode(PIN_PEDAL_IZQ, INPUT_PULLUP);
  pinMode(PIN_PEDAL_DER, INPUT_PULLUP);

  ledcAttach(PIN_LED_BT, FREC_PWM_LED, RES_PWM_LED);
  ledcAttach(PIN_LED_ESTADO, FREC_PWM_LED, RES_PWM_LED);
  escribirLedBt(false);
  escribirLedEstado(false);

#if MODO_SIMULACION_WOKWI
  Serial.println("Modo simulacion Wokwi activo.");
#else
  keyboard.begin();
  Serial.println("Bluetooth HID iniciado.");
#endif
  renderizarOLED();
}


// LOOP

void loop() {
  unsigned long ahora = millis();

#if !MODO_SIMULACION_WOKWI
  // Estado Bluetooth
  bool nuevoConectado = keyboard.isConnected();
  bool nuevoEmparejado = keyboard.isPaired();
  if (nuevoEmparejado != emparejado || nuevoConectado != conectado) {
    conectado = nuevoConectado;
    emparejado = nuevoEmparejado;
    renderizarOLED();
  }
#endif

  // Fin del destello del LED de estado
  if (destelloEstadoActivo && ahora - tiempoDestelloEstado >= DURACION_DESTELLO_ESTADO) {
    escribirLedEstado(false);
    destelloEstadoActivo = false;
  }

  // LED Bluetooth: parpadeo rápido sin emparejar, destello lento emparejado
  if (!emparejado) {
    if (ahora - tiempoParpadeo >= 150) {
      tiempoParpadeo = ahora;
      estadoLedBt = !estadoLedBt;
      escribirLedBt(estadoLedBt);
    }
  } else if (ahora - tiempoParpadeo >= (estadoLedBt ? 100UL : 2500UL)) {
    tiempoParpadeo = ahora;
    estadoLedBt = !estadoLedBt;
    escribirLedBt(estadoLedBt);
  }

  leerPedal(pedalIzq, ahora);
  leerPedal(pedalDer, ahora);

  renderizarOLED();
  delay(10);
}