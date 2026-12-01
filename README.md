# ARDUINO-SPI-MASTER-SLAVE-COMMUNICATION
Project title: SPI Communication Between Two Arduino Uno Boards Using Master–Slave Architecture.

Objective: Implement SPI communication between two Arduino Uno boards. One board acts as the Master and sends a
byte. The Slave receives the byte and echoes it back during a subsequent SPI transfer.

Learning outcomes: Understand MOSI, MISO, SCK and SS/CS; configure the Master using Arduino SPI library; configure
the Slave using AVR registers and an interrupt; understand full duplex, dummy bytes and interrupt handling; verify
communication using Serial Monitor.

Project Description
The Master selects the Slave by pulling CS LOW. It sends 0x25 on MOSI. After the first transfer, the Slave interrupt reads
the byte and loads the same value into SPDR. During a second transfer, the Master sends a dummy byte (0x00) to
generate clock pulses while the Slave returns the prepared echo byte on MISO.
This is an echo demonstration. The first response byte is ignored; the echo is collected during the second transfer.

Wiring connections
Connect both Arduino boards as follows:
|SPI signal	|Master Arduino|	Slave Arduino|
|MOSI	       |    Pin 11 |     	Pin 11|
|MISO	        |   Pin 12	 |     Pin 12|
|SCK	           |  Pin 13	  |    Pin 13|
|SS / CS	        | Pin 10	  |   Pin 10|
|GND	             |GND	    |  GND|

Understand the Master code
Code	                    Meaning
SPI.begin();	            Initializes SPI as Master
SPI.beginTransaction(...)	Configures SPI clock speed, bit order and mode
digitalWrite(10, LOW);	  Selects Slave
SPI.transfer(sendData);	  Sends data to Slave
SPI.transfer(0x00);	      Generates clock pulses and receives the Slave's response
SPI.endTransaction();	    Ends the SPI configuration transaction
digitalWrite(10, HIGH);	  Deselects Slave

Understand the Slave code
| Code | Meaning |
|---|---|
| #include <SPI.h> | Includes SPI definitions |
| pinMode(10, INPUT); | SS pin configured as input for Slave |
| SPCR |= (1 << SPE); | Enables SPI peripheral |
| SPCR |= (1 << SPIE); | Enables SPI interrupt |
| sei(); | Enables global interrupts |
| ISR(SPI_STC_vect) | Executes when SPI transfer completes |
| receivedData = SPDR; | Reads received byte |
| SPDR = receivedData; | Loads byte for the next transmission |

In this example, the Slave echoes the received byte on the next SPI transfer, not on the same byte transfer.
