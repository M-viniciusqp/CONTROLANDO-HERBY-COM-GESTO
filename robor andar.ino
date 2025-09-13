// ESP8266 - servidor HTTP simples para receber comandos do PC
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* ssid_ap = "ESP-ROBO";
const char* password_ap = "12345678";

ESP8266WebServer server(80);

// Ajuste estes pinos conforme seu NodeMCU/ESP (GPIO numbers)
const uint8_t PIN_A1 = 14; // D5
const uint8_t PIN_A2 = 12; // D6
const uint8_t PIN_B1 = 13; // D7
const uint8_t PIN_B2 = 15; // D8

void handleRoot() {
  server.send(200, "text/plain", "ESP8266 OK\nUse /cmd?c=F/T/P/E/D");
}

void handleCmd() {
  if (!server.hasArg("c")) {
    server.send(400, "text/plain", "missing c param");
    return;
  }
  String c = server.arg("c"); c.trim();
  String resp = "recebido: " + c + "\n";

  if (c == "D") { // Frente
    digitalWrite(PIN_A1, HIGH);
    digitalWrite(PIN_A2, LOW);
    digitalWrite(PIN_B1, HIGH);
    digitalWrite(PIN_B2, LOW);
    resp += "Frente";
  } else if (c == "E") { // Tras
    digitalWrite(PIN_A1, LOW);
    digitalWrite(PIN_A2, HIGH);
    digitalWrite(PIN_B1, LOW);
    digitalWrite(PIN_B2, HIGH);
    resp += "Tras";
  } else if (c == "T") { // Direita
    digitalWrite(PIN_A1, HIGH);
    digitalWrite(PIN_A2, LOW);
    digitalWrite(PIN_B1, LOW);
    digitalWrite(PIN_B2, HIGH);
    resp += "Direita";
  } else if (c == "F") { // Esquerda
    digitalWrite(PIN_A1, LOW);
    digitalWrite(PIN_A2, HIGH);
    digitalWrite(PIN_B1, HIGH);
    digitalWrite(PIN_B2, LOW);
    resp += "Esquerda";
  } else if (c == "P") { // Parar
    digitalWrite(PIN_A1, LOW);
    digitalWrite(PIN_A2, LOW);
    digitalWrite(PIN_B1, LOW);
    digitalWrite(PIN_B2, LOW);
    resp += "Parar";
  } else {
    resp += "comando desconhecido";
  }

  server.send(200, "text/plain", resp);
}

void setup() {
  Serial.begin(115200);
  delay(100);

  pinMode(PIN_A1, OUTPUT);
  pinMode(PIN_A2, OUTPUT);
  pinMode(PIN_B1, OUTPUT);
  pinMode(PIN_B2, OUTPUT);

  // Desliga motores no boot
  digitalWrite(PIN_A1, LOW);
  digitalWrite(PIN_A2, LOW);
  digitalWrite(PIN_B1, LOW);
  digitalWrite(PIN_B2, LOW);

  // Cria Access Point
  WiFi.softAP(ssid_ap, password_ap);
  IPAddress IP = WiFi.softAPIP();
  Serial.print("AP criado. IP = ");
  Serial.println(IP);

  server.on("/", handleRoot);
  server.on("/cmd", handleCmd);
  server.begin();
  Serial.println("HTTP server iniciado");
}

void loop() {
  server.handleClient();
}
