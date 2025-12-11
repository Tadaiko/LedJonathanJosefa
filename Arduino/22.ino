#include <WiFiNINA.h>

char ssid[] = "SinGarabatos";
char pass[] = "PrometoNoDecirGarabatos";

WiFiServer server(80);
const int ledPin1 = 12;
const int ledPin2 = 11;
const int ledPin3 = 10;
const int ledPin4 = 13;

void setup() {
  Serial.begin(9600);
  pinMode(ledPin1, OUTPUT);
  pinMode(ledPin2, OUTPUT);
  pinMode(ledPin3, OUTPUT);
  pinMode(ledPin4, OUTPUT);

  // --- CONFIGURAR IP ESTÁTICA ---
  IPAddress ip(172,16,100,2);       
  IPAddress gateway(172,16,100,1);    
  IPAddress subnet(255,255,255,0);   
  WiFi.config(ip, gateway, subnet);

  Serial.print("Conectando a ");
  Serial.println(ssid);
  WiFi.begin(ssid, pass);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConectado al router!");
  Serial.print("IP del Arduino: ");
  Serial.println(WiFi.localIP());

  server.begin();
}

void loop() {
  WiFiClient client = server.available();

  if (client) {
    String request = client.readStringUntil('\n');
    client.flush();

    if (request.indexOf("/LED1/ON") != -1) {
      digitalWrite(ledPin1, HIGH);
      Serial.println("Led 1 ON");
      responder(client, "LED n°1 encendido");
      
    } else if (request.indexOf("/LED1/OFF") != -1) {
      digitalWrite(ledPin1, LOW);
      Serial.println("Led 1 OFF");
      responder(client, "LED n°1 apagado");
      
    } else if (request.indexOf("/LED2/ON") != -1) {
      digitalWrite(ledPin2, HIGH);
      Serial.println("LED 2 ON");
      responder(client, "LED 2 encendido");
      
    } else if (request.indexOf("/LED2/OFF") != -1) {
      digitalWrite(ledPin2, LOW);
      Serial.println("LED 2 OFF");
      responder(client, "LED 2 apagado");
      
    } else if (request.indexOf("/LED3/ON") != -1) {
      digitalWrite(ledPin3, HIGH);
      Serial.println("LED 3 ON");
      responder(client, "LED 3 encendido");
      
    } else if (request.indexOf("/LED3/OFF") != -1) {
      digitalWrite(ledPin3, LOW);
      Serial.println("LED 3 OFF");
      responder(client, "LED 3 apagado");
      
    } else if (request.indexOf("/LED4/ON") != -1) {
      digitalWrite(ledPin4, HIGH);
      Serial.println("LED 4 ON");
      responder(client, "LED 4 encendido");
      
    } else if (request.indexOf("/LED4/OFF") != -1) {
      digitalWrite(ledPin4, LOW);
      Serial.println("LED 4 OFF");
      responder(client, "LED 4 apagado");
      
    } else {
      responder(client, "Comando no reconocido");
    }
  }
}

void responder(WiFiClient &client, String mensaje) {
  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type: text/plain");
  client.println("Access-Control-Allow-Origin: *");
  client.println("Connection: close");
  client.println();
  client.println(mensaje);
  client.stop();
}