/*
  A1M8 LiDAR + Arduino Uno R4 WiFi
  Using Option A voltage divider (5.1kΩ over 10kΩ)
  Hardware Serial1 on pins 0 (RX) and 1 (TX)
*/

void setup() {
  // Start Serial monitor (USB) for debugging
  Serial.begin(115200);
  // Start LiDAR serial (pins RX0, TX1)
  Serial1.begin(115200);

  delay(1000);
  Serial.println("A1M8 LiDAR initialized...");
}

void loop() {
  // Wait for a full 9-byte frame
  if (Serial1.available() >= 9) {
    uint8_t frame[9];
    Serial1.readBytes(frame, 9);

    // Verify frame header (0x59 0x59)
    if (frame[0] == 0x59 && frame[1] == 0x59) {
      uint16_t distance  = frame[2] | (frame[3] << 8);   // cm
      uint16_t strength  = frame[4] | (frame[5] << 8);   // signal strength
      int16_t temperature = ((frame[6] | (frame[7] << 8)) / 8) - 256; // °C
      uint8_t checksum   = frame[8];

      // Optional checksum verification (simple sum of first 8 bytes)
      uint8_t sum = 0;
      for (int i = 0; i < 8; i++) sum += frame[i];
      if (sum == checksum) {
        Serial.print("Distance: ");
        Serial.print(distance);
        Serial.print(" cm | Strength: ");
        Serial.print(strength);
        Serial.print(" | Temp: ");
        Serial.print(temperature);
        Serial.println(" °C");
      } else {
        Serial.println("Checksum error!");
      }
    } else {
      // Realign to next valid frame header if misaligned
      Serial1.read(); // discard one byte
    }
  }
}
