#include <SPI.h>

#define SPI_SCK_PIN  18
#define SPI_MISO_PIN 19
#define SPI_MOSI_PIN 23
#define SPI_CS_PIN   4

unsigned long lastSend = 0;

void setup() {
  Serial.begin(115200);
  delay(500);

  pinMode(SPI_CS_PIN, OUTPUT);
  digitalWrite(SPI_CS_PIN, HIGH); // Keep CS HIGH when idle

  SPI.begin(SPI_SCK_PIN, SPI_MISO_PIN, SPI_MOSI_PIN, SPI_CS_PIN);
  Serial.println("[SPI_LOOPBACK] Started (1 MHz, MSBFIRST, MODE0).");
}

void loop() {
  if (millis() - lastSend >= 1000) {
    lastSend = millis();

    SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));
    digitalWrite(SPI_CS_PIN, LOW);
    byte rx = SPI.transfer(0xA5);
    digitalWrite(SPI_CS_PIN, HIGH);
    SPI.endTransaction();

    Serial.print("Sent 0xA5, received 0x");
    if (rx < 0x10) Serial.print("0");
    Serial.println(rx, HEX);
  }
}
