#include <SPI.h>
#include <Ethernet.h>
#include <PubSubClient.h>
#include <Servo.h>

byte mac[]    = { 0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0xED };
IPAddress ip(192, 168, 1, 177);
IPAddress server(192, 168, 1, 100); // IP de tu broker Mosquitto

EthernetClient ethClient;
PubSubClient client(ethClient);
Servo servoMotor;

const int tempPin = A0;

void callback(char* topic, byte* payload, unsigned int length) {
  payload[length] = '\0'; 
  String msg = String((char*)payload);

  if (String(topic) == "arduino/servo") {
    int angle = msg.toInt();
    servoMotor.write(angle); // mover servo según comando
  }
}

void reconnect() {
  while (!client.connected()) {
    if (client.connect("arduinoClient")) {
      client.subscribe("arduino/servo");
    } else {
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(9600);
  servoMotor.attach(9);
  Ethernet.begin(mac, ip);
  client.setServer(server, 1883);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();

  // Lectura de temperatura
  int value = analogRead(tempPin);
  float voltage = value * (5.0 / 1023.0);
  float tempC = voltage * 100; // LM35 → 10mV/°C

  // Publicar temperatura cada 2s
  static unsigned long lastMsg = 0;
  if (millis() - lastMsg > 2000) {
    lastMsg = millis();
    char msg[16];
    dtostrf(tempC, 4, 1, msg);
    client.publish("arduino/temp", msg);
  }
}
