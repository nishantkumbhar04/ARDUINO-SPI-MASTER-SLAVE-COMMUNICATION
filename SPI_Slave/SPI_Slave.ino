#include <SPI.h>

volatile byte receivedData = 0;

void setup() {
  pinMode(10, INPUT);

  SPCR |= (1 << SPE);  // Enable SPI in Slave mode
  SPCR |= (1 << SPIE); // Enable SPI interrupt

  sei();               // Enable global interrupts
}

ISR(SPI_STC_vect) {
  receivedData = SPDR; // Read received data
  SPDR = receivedData; // Prepare response
}

void loop() {
}