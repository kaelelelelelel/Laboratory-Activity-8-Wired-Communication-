#define UART_TX_PIN 17
#define UART_RX_PIN 16

unsigned long lastSend = 0;

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, UART_RX_PIN, UART_TX_PIN);
  delay(500);
  Serial.println("[UART_LOOPBACK] Started at 9600 baud (8N1).");
}

void loop() {
  if (millis() - lastSend >= 1000) {
    lastSend = millis();
    Serial2.println("PING");
  }

  while (Serial2.available()) {
    char c = Serial2.read();
    Serial.write(c);
  }
}
