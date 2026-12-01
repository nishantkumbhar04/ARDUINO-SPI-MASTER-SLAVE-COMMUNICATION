#include <SPI.h>

void setup() {
  Serial.begin(9600);

  pinMode(10, OUTPUT);
  digitalWrite(10, HIGH);

  SPI.begin();
}

void loop() {
  byte sendData = 0x25;
  byte receivedData;

  digitalWrite(10, LOW); // Select Slave

  SPI.beginTransaction(SPISettings(1000000,
                                  MSBFIRST,
                                  SPI_MODE0));

  SPI.transfer(sendData);   // Send 0x25
  receivedData = SPI.transfer(0x00); // Receive echo

  SPI.endTransaction();

  digitalWrite(10, HIGH);  // Deselect Slave

  Serial.print("Received from Slave: ");
  Serial.println(receivedData, HEX);

  delay(1000);
}