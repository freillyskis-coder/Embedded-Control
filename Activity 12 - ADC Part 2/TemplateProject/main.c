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

void ADCInit();

// Add global variables here as needed.

uint16_t adc0_val=0, adc1_val=0;
float adc0_est=0, adc1_est=0;
uint16_t sample_number;
float pb24Voltage;
uint16_t pb24_val;
uint16_t its_val;
float itsV;
float pb24temp;
float itsT;

uint16_t supplyval;
float supplyV;

int main() {      /// Main Function ///
  
    // Add local variables here as needed.
    
    // We will always call the sysInit function first to set 
    // up the microcontroller for how we are going to use it.
    // Do not use printf() above this line
    sysInit();
    ADCInit();
    // Place initialization code (or run-once) code here
    float vcal = 0.0008057*FACTORYREGION->TEMP_SENSE0;
    printf("start\n");
    while(1) {  
        // Place code that runs continuously in here
        
        delay_cycles(32e5);
        
        ADC_startConversion(ADC0);
        //ADC_startConversion(ADC1);
        while (ADC_getStatus(ADC0) != 0) {}
        pb24_val = ADC_getResult(ADC0, 1);
        its_val =  ADC_getResult(ADC0, 2);
        supplyval = ADC_getResult(ADC0, 3);
        adc0_val = ADC_getResult(ADC0, 0);
        
        adc0_est = ((float)adc0_val / 4095.0f) * 2.5f;
        pb24Voltage = ((float)pb24_val / 4095.0f) * 2.5f;
        itsV = ((float)its_val / 4095.0f) * 2.5f;
        supplyV = 3 * ((float)supplyval / 4095.0f) * 2.5f;

        pb24temp =  -1.15888*pb24Voltage*pb24Voltage*pb24Voltage*pb24Voltage 
                    +48.695*pb24Voltage*pb24Voltage*pb24Voltage 
                    -198.88*pb24Voltage*pb24Voltage 
                    +472.88*pb24Voltage 
                    -423.8;
        itsT = 555.56*(vcal - itsV) + 30;
        
        printf("Sample %u | Pot: ADC=%u, V=%0.3f V | PB24: ADC=%u, V=%0.3f V, Temp=%0.2f C | ITS: ADC=%u, V=%0.3f V, Temp=%0.2f C | Supply: ADC=%u, VDD=%0.3f V\r\n", ++sample_number, adc0_val, adc0_est, pb24_val, pb24Voltage, pb24temp, its_val, itsV, itsT, supplyval, supplyV);
    }   
}      /// End Main Function ///  

// Add function declarations here as needed

void ADCInit(){
    ADC_Config config;
    config.res = ADC_RESOLUTION_12BIT;
    config.sequence = ADC_SEQ_SEQUENCE;
    config.repeat = ADC_REPEAT_DISABLED;
    config.trigsrc = 0;
    config.memStart = ADC_MEM_INDEX_0;
    config.memEnd = ADC_MEM_INDEX_3;
    ADC_initADC(ADC0, &config);
    
    
    ADC_ChanConfig chanConf0;
    chanConf0.channel = 7;
    chanConf0.vref = ADC_VREF_INT;
    chanConf0.mem = ADC_MEM_INDEX_0;
    chanConf0.trigMode = ADC_TRIGMODE_AUTO;
    ADC_initChannel(ADC0, &chanConf0);

    ADC_ChanConfig chanConf1; //pb24
    chanConf1.channel = 5;
    chanConf1.vref = ADC_VREF_INT;
    chanConf1.mem = ADC_MEM_INDEX_1;
    chanConf1.trigMode = ADC_TRIGMODE_AUTO;
    ADC_initChannel(ADC0, &chanConf1);

    ADC_ChanConfig chanConf2; //internal temp sensor
    chanConf2.channel = 11;
    chanConf2.vref = ADC_VREF_INT;
    chanConf2.mem = ADC_MEM_INDEX_2;
    chanConf2.trigMode = ADC_TRIGMODE_AUTO;
    ADC_initChannel(ADC0, &chanConf2);

    ADC_ChanConfig chanConf3; //supply monitro
    chanConf3.channel = 15; 
    chanConf3.vref = ADC_VREF_INT;
    chanConf3.mem = ADC_MEM_INDEX_3;
    chanConf3.trigMode = ADC_TRIGMODE_AUTO;
    ADC_initChannel(ADC0, &chanConf3);
    
    
    GPIO_initPeripheralAnalogFunction(GPIOA, GPIO_PIN22);
    GPIO_initPeripheralAnalogFunction(GPIOB, GPIO_PIN24);
    VREF_setReference(VREF, VREF_V_2V5);  

    ADC_enableConversions(ADC0);
}
// Add interrupt functions last so they are easy to find
