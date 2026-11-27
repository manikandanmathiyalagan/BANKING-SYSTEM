# BANKING-SYSTEM
#include "thingProperties.h"

// Define UART pins (Example for ESP32: RX=16, TX=17)
#define RXD2 16
#define TXD2 17

void setup() {
  // USB Serial for debugging
  Serial.begin(9600);
  delay(1500);

  // UART connected to LPC2129 (9600 baud rate)
  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);

  // Initialize Arduino Cloud properties
  initProperties();

  // Connect to Arduino IoT Cloud
  ArduinoCloud.begin(ArduinoIoTPreferredConnection);
  
  setDebugMessageLevel(2);
  ArduinoCloud.printDebugInfo();
}

void loop() {
  ArduinoCloud.update();
}

// This function runs automatically whenever the dashboard switch changes
void onLedControlChange() {
  if (ledControl) {
    Serial2.write('1'); // Send '1' to LPC2129 to turn LED ON
    Serial.println("Sent '1' to LPC2129 -> LED ON");
  } else {
    Serial2.write('0'); // Send '0' to LPC2129 to turn LED OFF
    Serial.println("Sent '0' to LPC2129 -> LED OFF");
  }
}
