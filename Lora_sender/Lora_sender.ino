#include <SPI.h>
#include <LoRa.h>

// Define the pins used by the LoRa transceiver module
#define ss 5
#define rst 14
#define dio0 26

void setup() {
  Serial.begin(115200);
  while (!Serial);
  Serial.println("LoRa Sender");

  LoRa.setPins(ss, rst, dio0);

  while (!LoRa.begin(433E6)) { // Replace 433E6 with your region's frequency
    Serial.println(".");
    delay(500);
  }
  LoRa.setSyncWord(0xF1); // Sync word to match the receiver
  Serial.println("LoRa Initializing OK!");
}

void loop() {
  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    command.trim(); // Remove any extra whitespace or newline characters
    if (!command.isEmpty()) {
      LoRa.beginPacket();
      LoRa.print(command);
      LoRa.endPacket();
      Serial.println("Command Sent: " + command);
    }
  }
}
