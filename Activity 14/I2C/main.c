////////////////////////////////////////////////////////////////////////
//** ENGR-2350 Template Project 
//** NAME: Finnian Reilly
//** RIN: 662123514
//** TEMPLATE VERSION: v.99.1 (2026-10-27)
//** This is the base project for several activities and labs throughout
//** the course.  The outline provided below isn't necessarily *required*
//** by a C program; however, this format is required within ENGR-2350
//** to ease debugging/grading by the staff.
////////////////////////////////////////////////////////////////////////

// We'll always add this include statement. This basically takes the
// code contained within the "engr2350_mspm0.h" file and adds it here.
#include "engr2350_mspm0.h"

// Add function prototypes here as needed.
void gpioInit();
void I2CInit();
uint16_t readCompass();
uint16_t readRanger();

// Add global variables here as needed.


int main() {      /// Main Function ///
  
    // Add local variables here as needed.

    // We will always call the sysInit function first to set 
    // up the microcontroller for how we are going to use it.
    // Do not use printf() above this line
    sysInit();
    gpioInit();
    I2CInit();
    // Place initialization code (or run-once) code here
    
    while(1) {  
        // Place code that runs continuously in here
        uint16_t compass = readCompass();
        uint16_t ranger = readRanger();
        printf("Compass: %4u\tRanger: %4u\r\n",compass,ranger);
        delay_cycles(3.2e6); // Wait 1/10 of a second
    }   
}      /// End Main Function ///  

// Add function declarations here as needed
void gpioInit(){
    GPIO_initPeripheralFunction(GPIOA, GPIO_PIN15 | GPIO_PIN16, 4);
    GPIO_setOpenDrain(GPIOA, GPIO_PIN15 | GPIO_PIN16);
}

void I2CInit(){
    I2C_ControllerConfig config;
    config.bitRate = 100000;
    config.busclkRate = 32000000;
    config.addrMode = I2C_ADDR_MODE_7BIT;
    I2C_initController(I2C1, &config);
}

uint16_t readCompass(){
    uint8_t compassData[2];
    I2C_readData(I2C1, 0x60, 2, compassData, 2);
    return (compassData[0]<<8 | compassData[1]);
}

uint16_t readRanger(){
    uint8_t rangerData[2];
    uint8_t command = 0x51;
    I2C_readData(I2C1, 0x70, 2, rangerData, 2);
    I2C_writeData(I2C1, 0x70, 0, &command, 1);
    return (rangerData[0]<<8 | rangerData[1]);
}
// Add interrupt functions last so they are easy to find
