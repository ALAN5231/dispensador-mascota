
#include <WiFi.h>
#include <WebServer.h>


const char* ssid = "Wi-Fi IPN";
const char* password = "";



#define STEP_PIN 18
#define DIR_PIN 5
#define EN_PIN 21

// =====================================
// SENSOR HC-SR04
// =====================================

#define TRIG_PIN 17
#define ECHO_PIN 16

// =====================================
// CALIBRACION DEL CONTENEDOR
// =====================================

const float DISTANCIA_VACIO = 17.5;
const float DISTANCIA_LLENO = 2.6;
const float DISTANCIA_MAXIMA_LECTURA = 60.0;


const int PASOS_50G = 100;
const int PASOS_100G = 200;
const int PASOS_150G = 300;


const unsigned long INTERVALO_PASO_US = 6000;


WebServer server(80);

float distancia = 0.0;
int nivel = 0;

bool lecturaValida = false;

bool motorActivo = false;
bool stepAlto = false;

int pasosRestantes = 0;

unsigned long ultimoPasoUs = 0;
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

  unsigned long duracion =
    pulseIn(ECHO_PIN, HIGH, 30000);

  if (duracion == 0) {
    lecturaValida = false;
    return;
  }

  float nuevaDistancia =
    duracion * 0.0343 / 2.0;

  if (nuevaDistancia < 2.0 ||
      nuevaDistancia > DISTANCIA_MAXIMA_LECTURA) {

    lecturaValida = false;
    return;
  }

  distancia = nuevaDistancia;

  float porcentaje =
    ((DISTANCIA_VACIO - distancia) /
    (DISTANCIA_VACIO - DISTANCIA_LLENO)) * 100.0;

  nivel = constrain((int)round(porcentaje), 0, 100);

  lecturaValida = true;
}

void iniciarDispensado() {

  configurarCORS();

  if (!server.hasArg("grams")) {

    server.send(400, "application/json",
      "{\"success\":false,\"message\":\"Falta el parametro grams\"}");

    return;
  }

  if (motorActivo) {

    server.send(409, "application/json",
      "{\"success\":false,\"message\":\"El motor esta ocupado\"}");

    return;
  }

  int gramos = server.arg("grams").toInt();

  int pasos = 0;

  if (gramos == 50) {
    pasos = PASOS_50G;
  }
  else if (gramos == 100) {
    pasos = PASOS_100G;
  }
  else if (gramos == 150) {
    pasos = PASOS_150G;
  }
  else {

    server.send(400, "application/json",
      "{\"success\":false,\"message\":\"Cantidad no valida\"}");

    return;
  }

  pasosRestantes = pasos;

  motorActivo = true;
  stepAlto = false;

  ultimoPasoUs = micros();

  digitalWrite(DIR_PIN, HIGH);
  digitalWrite(STEP_PIN, LOW);
  digitalWrite(EN_PIN, LOW);

  Serial.print("Simulacion de ");
  Serial.print(gramos);
  Serial.print(" gramos. Pasos: ");
  Serial.println(pasos);

  String respuesta = "{\"success\":true,\"grams\":";
  respuesta += String(gramos);
  respuesta += ",\"steps\":";
  respuesta += String(pasos);
  respuesta += ",\"message\":\"Movimiento iniciado\"}";

  server.send(200, "application/json", respuesta);
}



void consultarEstado() {

  configurarCORS();

  String json = "{";

  json += "\"distance\":" + String(distancia, 1) + ",";
  json += "\"level\":" + String(nivel) + ",";
  json += "\"valid\":" +
    String(lecturaValida ? "true" : "false") + ",";
  json += "\"motor\":" +
    String(motorActivo ? "true" : "false");

  json += "}";

  server.send(200, "application/json", json);
}

// =====================================
// RESPUESTA OPTIONS
// =====================================

void responderOptions() {

  configurarCORS();
  server.send(204);
}


void actualizarMotor() {

  if (!motorActivo) return;

  unsigned long ahora = micros();

  if (ahora - ultimoPasoUs < INTERVALO_PASO_US) {
    return;
  }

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

      Serial.println("Movimiento terminado");
    }
  }
}


void setup() {

  Serial.begin(115200);

  // MOTOR

  pinMode(STEP_PIN, OUTPUT);
  pinMode(DIR_PIN, OUTPUT);
  pinMode(EN_PIN, OUTPUT);

  digitalWrite(STEP_PIN, LOW);
  digitalWrite(DIR_PIN, HIGH);
  digitalWrite(EN_PIN, HIGH);

  // SENSOR

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);

  // WIFI

  WiFi.begin(ssid, password);

  Serial.print("Conectando al Wi-Fi");

  while (WiFi.status() != WL_CONNECTED) {

    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Wi-Fi conectado correctamente");

  Serial.print("IP del ESP32: ");
  Serial.println(WiFi.localIP());

  // RUTAS HTTP

  server.on("/status", HTTP_GET, consultarEstado);

  server.on("/dispense", HTTP_POST, iniciarDispensado);

  server.on("/status", HTTP_OPTIONS, responderOptions);

  server.on("/dispense", HTTP_OPTIONS, responderOptions);

  server.begin();

  Serial.println("Servidor HTTP iniciado");
}


void loop() {

  server.handleClient();

  // ACTUALIZAR SENSOR CADA 300 ms

  if (millis() - ultimaLecturaMs >= 300) {

    ultimaLecturaMs = millis();

    medirDistancia();

    if (lecturaValida) {

      Serial.print("Distancia: ");
      Serial.print(distancia);

      Serial.print(" cm | Nivel: ");
      Serial.print(nivel);

      Serial.println("%");

    } else {

      Serial.println("Lectura no valida");
    }
  }

  // ACTUALIZAR MOTOR

  actualizarMotor();
}
