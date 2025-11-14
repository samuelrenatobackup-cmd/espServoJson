#include <BluetoothSerial.h>
#include <ArduinoJson.h>
#include <ESP32Servo.h>

int servoPin = 18;
Servo servo;  

BluetoothSerial BT;

uint8_t endSlave[] = {0x14, 0x33, 0x5C, 0x52, 0x08, 0x76};

unsigned long ultimoTempo = 0;
const unsigned long intervalo = 500;
int led = 2;
void setup() {
  Serial.begin(9600);
  servo.attach(servoPin);
  pinMode(led, OUTPUT);
  if (BT.begin("EspMasterSamuel", true)) {
    Serial.println("Bluetooth iniciado (MASTER)");
  } else {
    while (true);
  }

  if (BT.connect(endSlave)) {
    Serial.println("Conectado com sucesso ao slave!");
  } else {
    Serial.println("Falha na conexão.");
  }
}

void loop() {
  if (BT.available()) {
    String mensagemRecebida = BT.readString();
    Serial.println("Recebido: " + mensagemRecebida);

    JsonDocument doc;
    DeserializationError erro = deserializeJson(doc, mensagemRecebida);

    if (erro) {
      return;
    }

    int valor = doc["valor"];

    unsigned long agora = millis();
    if (agora - ultimoTempo >= intervalo) {
      ultimoTempo = agora;
      servo.write(valor);
 if (valor >= 40) {
        digitalWrite(led, HIGH);
      } else {
        digitalWrite(led, LOW);

  }
}
  }
}
