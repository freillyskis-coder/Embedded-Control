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

int main() {      /// Main Function ///
  
    // Add local variables here as needed.

    // We will always call the sysInit function first to set 
    // up the microcontroller for how we are going to use it.
    // Do not use printf() above this line
    sysInit();
    ADCInit();
    // Place initialization code (or run-once) code here
    
    printf("start\n");
    while(1) {  
        // Place code that runs continuously in here
        
        delay_cycles(32e5);
        
        ADC_startConversion(ADC0);
        ADC_startConversion(ADC1);
        while (ADC_getStatus(ADC0) != 0) {}
        while (ADC_getStatus(ADC1) != 0) {}
        adc0_val = ADC_getResult(ADC0, 0);
        adc0_est = ((float)adc0_val / 4095.0f) * 2.5f;
        adc1_val = ADC_getResult(ADC1, ADC_MEM_INDEX_0);
        adc1_est = ((float)adc1_val / 255.0f) * 2.5f;
        printf("%u\t%5u\t%f\t%5u\t%f\r\n",++sample_number,adc0_val,adc0_est,adc1_val,adc1_est);
    }   
}      /// End Main Function ///  

// Add function declarations here as needed

void ADCInit(){
    ADC_Config config;
    config.res = ADC_RESOLUTION_12BIT;
    config.sequence = ADC_SEQ_SINGLE;
    config.repeat = ADC_REPEAT_DISABLED;
    config.trigsrc = 0;
    ADC_initADC(ADC0, &config);
    
    ADC_Config config1;
    config1.res = ADC_RESOLUTION_8BIT;
    config1.sequence = ADC_SEQ_SINGLE;
    config1.repeat = ADC_REPEAT_DISABLED;
    config1.trigsrc = 0;
    config1.memStart = ADC_MEM_INDEX_0;
    config1.memEnd = ADC_MEM_INDEX_0;
    ADC_initADC(ADC1, &config1);

    ADC_ChanConfig chanConf;
    chanConf.channel = 7;
    chanConf.vref = ADC_VREF_INT;
    chanConf.mem = ADC_MEM_INDEX_0;
    chanConf.trigMode = ADC_TRIGMODE_AUTO;
    ADC_initChannel(ADC0, &chanConf);

    ADC_ChanConfig chanConf1;
    chanConf1.channel = 8;
    chanConf1.vref = ADC_VREF_INT;
    chanConf1.mem = ADC_MEM_INDEX_0;
    chanConf1.trigMode = ADC_TRIGMODE_AUTO;
    ADC_initChannel(ADC1, &chanConf1);
    
    //GPIO_initDigitalInput(GPIOA, GPIO_PIN22);
    GPIO_initPeripheralAnalogFunction(GPIOA, GPIO_PIN22);
    
    VREF_setReference(VREF, VREF_V_2V5);  

    ADC_enableConversions(ADC0);
    ADC_enableConversions(ADC1);
}
// Add interrupt functions last so they are easy to find
