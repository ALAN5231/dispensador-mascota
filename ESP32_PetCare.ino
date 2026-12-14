#include <WiFi.h>
#include <WebServer.h>

// Sustituye estos valores por los de tu red Wi-Fi.
const char* ssid = "NOMBRE_DE_TU_WIFI";
const char* password = "CONTRASENA_WIFI";

// DRV8825
#define STEP_PIN 18
#define DIR_PIN 5
#define EN_PIN 21

// HC-SR04 (con la alimentación de 3.3 V que ya probaste)
#define TRIG_PIN 17
#define ECHO_PIN 16

// Calibración del contenedor
const float DISTANCIA_VACIO = 17.0;
const float DISTANCIA_LLENO = 2.6;
const float DISTANCIA_MAXIMA_LECTURA = 60.0;

// Movimientos de prueba; NO son gramos reales calibrados.
const int PASOS_50G = 100;
const int PASOS_100G = 200;
const int PASOS_150G = 300;

// Temporización del motor (microsegundos entre flancos ascendentes).
const unsigned long INTERVALO_PASO_US = 6000;

WebServer server(80);

float distancia = 0.0;
int nivel = 0;
bool lecturaValida = false;

bool motorActivo = false;
int pasosRestantes = 0;
unsigned long ultimoPasoUs = 0;
bool stepAlto = false;

unsigned long ultimaLecturaMs = 0;

void configurarCORS() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
  server.sendHeader("Cache-Control", "no-store");
}

void medirDistancia() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duracion = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duracion == 0) {
    lecturaValida = false;
    return;
  }

  float nuevaDistancia = duracion * 0.0343f / 2.0f;

  if (nuevaDistancia < 2.0f || nuevaDistancia > DISTANCIA_MAXIMA_LECTURA) {
    lecturaValida = false;
    return;
  }

  distancia = nuevaDistancia;

  float porcentaje =
    ((DISTANCIA_VACIO - distancia) /
     (DISTANCIA_VACIO - DISTANCIA_LLENO)) * 100.0f;

  nivel = constrain((int)roundf(porcentaje), 0, 100);
  lecturaValida = true;
}

void iniciarDispensado() {
  if (!server.hasArg("grams")) {
    configurarCORS();
    server.send(400, "application/json",
      "{\"success\":false,\"message\":\"Falta el parámetro grams\"}");
    return;
  }

  if (motorActivo) {
    configurarCORS();
    server.send(409, "application/json",
      "{\"success\":false,\"message\":\"El motor está ocupado\"}");
    return;
  }

  int gramos = server.arg("grams").toInt();
  int pasos = 0;

  if (gramos == 50) pasos = PASOS_50G;
  else if (gramos == 100) pasos = PASOS_100G;
  else if (gramos == 150) pasos = PASOS_150G;
  else {
    configurarCORS();
    server.send(400, "application/json",
      "{\"success\":false,\"message\":\"Cantidad no válida\"}");
    return;
  }

  pasosRestantes = pasos;
  motorActivo = true;
  stepAlto = false;
  ultimoPasoUs = micros();

  digitalWrite(DIR_PIN, HIGH);
  digitalWrite(STEP_PIN, LOW);
  digitalWrite(EN_PIN, LOW);
  delayMicroseconds(20);

  Serial.printf("Prueba de %d g simulados: %d pasos\n", gramos, pasos);

  configurarCORS();
  String json = "{\"success\":true,\"grams\":";
  json += String(gramos);
  json += ",\"steps\":";
  json += String(pasos);
  json += ",\"message\":\"Movimiento iniciado\"}";
  server.send(200, "application/json", json);
}

void consultarEstado() {
  configurarCORS();

  String json = "{";
  json += "\"distance\":" + String(distancia, 1) + ",";
  json += "\"level\":" + String(nivel) + ",";
  json += "\"valid\":" + String(lecturaValida ? "true" : "false") + ",";
  json += "\"motor\":" + String(motorActivo ? "true" : "false");
  json += "}";

  server.send(200, "application/json", json);
}

void responderOptions() {
  configurarCORS();
  server.send(204);
}

void actualizarMotor() {
  if (!motorActivo) return;

  unsigned long ahora = micros();

  if (ahora - ultimoPasoUs < INTERVALO_PASO_US) return;
  ultimoPasoUs = ahora;

  if (!stepAlto) {
    digitalWrite(STEP_PIN, HIGH);
    stepAlto = true;
  } else {
    digitalWrite(STEP_PIN, LOW);
    stepAlto = false;
    pasosRestantes--;

    if (pasosRestantes <= 0) {
      motorActivo = false;
      digitalWrite(EN_PIN, HIGH);
      Serial.println("Movimiento del motor terminado");
    }
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(STEP_PIN, OUTPUT);
  pinMode(DIR_PIN, OUTPUT);
  pinMode(EN_PIN, OUTPUT);

  digitalWrite(STEP_PIN, LOW);
  digitalWrite(DIR_PIN, HIGH);
  digitalWrite(EN_PIN, HIGH);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);

  WiFi.begin(ssid, password);
  Serial.print("Conectando al Wi-Fi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Wi-Fi conectado");
  Serial.print("IP del ESP32: ");
  Serial.println(WiFi.localIP());

  server.on("/status", HTTP_GET, consultarEstado);
  server.on("/dispense", HTTP_POST, iniciarDispensado);

  server.on("/status", HTTP_OPTIONS, responderOptions);
  server.on("/dispense", HTTP_OPTIONS, responderOptions);

  server.begin();
  Serial.println("Servidor HTTP iniciado");
}

void loop() {
  server.handleClient();

  if (millis() - ultimaLecturaMs >= 300) {
    ultimaLecturaMs = millis();
    medirDistancia();

    if (lecturaValida) {
      Serial.printf("Distancia: %.1f cm | Nivel: %d%%\n", distancia, nivel);
    } else {
      Serial.println("Lectura ultrasónica no válida");
    }
  }

  actualizarMotor();
}
