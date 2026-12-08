////////////////////////////////////////////////////////////////////////
//** ENGR-2350 Template Project 
//** NAME: Finnian Reilly
//** RIN: 662123514
//** TEMPLATE VERSION: v.99 (2026-01-05)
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
void timerInit();

// Add global variables here as needed.


int main() {      /// Main Function ///
  
    // Add local variables here as needed.

    // We will always call the sysInit function first to set 
    // up the microcontroller for how we are going to use it.
    // Do not use printf() above this line
    sysInit();
    gpioInit();
    timerInit();
    // Place initialization code (or run-once) code here
    int16_t leftPWM = 80; 
    int16_t rightPWM = 80; 
    uint8_t command;
    uint8_t tankTurn = 1;
    uint8_t fastMode = 0; //speed of the car
    
    while(1) {  
        // Place code that runs continuously in here
        command = (GPIO_readPins(GPIOB, GPIO_PIN0) != 0)<<0;
        command |= (GPIO_readPins(GPIOB, GPIO_PIN1) != 0)<<1;
        command |= (GPIO_readPins(GPIOB, GPIO_PIN2) != 0)<<2;

        if(command == 0){//no IR 
            //continue doing last command
        }
        else if(command == 1){ //001, forward
            GPIO_setPins(GPIOB, GPIO_PIN15 | GPIO_PIN16); // enables motors
            GPIO_clearPins(GPIOB, GPIO_PIN0 | GPIO_PIN8); //sets dir forward
            leftPWM = (fastMode + 1)*399;
            Timers_setCCRValue(TIMG8, CCR1, leftPWM);
            rightPWM = (fastMode + 1)*399;
            Timers_setCCRValue(TIMG8, CCR0, rightPWM);
        }
        else if(command == 2){ //010, backward
            GPIO_setPins(GPIOB, GPIO_PIN15 | GPIO_PIN16); // enables motors
            GPIO_setPins(GPIOB, GPIO_PIN0 | GPIO_PIN8); //sets dir backward
            leftPWM = 399;
            rightPWM = 399;
            Timers_setCCRValue(TIMG8, CCR1, leftPWM);
            Timers_setCCRValue(TIMG8, CCR0, rightPWM);
        }
        else if(command == 3){// 011, left
            GPIO_setPins(GPIOB, GPIO_PIN15 | GPIO_PIN16); // enables motors
            if(tankMode){
                GPIO_clearPins(GPIOB, GPIO_PIN0); //right forward
                GPIO_setPins(GPIOB, GPIO_PIN8); //left backward
                leftPWM = 399*(fastMode+1);
                rightPWM = 399*(fastMode+1);
                Timers_setCCRValue(TIMG8, CCR1, leftPWM);
                Timers_setCCRValue(TIMG8, CCR0, rightPWM);
            }
            else{
                GPIO_clearPins(GPIOB, GPIO_PIN0 | GPIO_PIN8); //both forward
                leftPWM = 300;
                rightPWM = 399;
                Timers_setCCRValue(TIMG8, CCR1, leftPWM);
                Timers_setCCRValue(TIMG8, CCR0, rightPWM);
            }
        }
        else if(command == 4){// 100, right
            GPIO_setPins(GPIOB, GPIO_PIN15 | GPIO_PIN16); // enables motors
            if(tankMode){
                GPIO_clearPins(GPIOB, GPIO_PIN8); //left forward
                GPIO_setPins(GPIOB, GPIO_PIN0); //right backward
                leftPWM = 399*(fastMode+1);
                rightPWM = 399*(fastMode+1);
                Timers_setCCRValue(TIMG8, CCR1, leftPWM);
                Timers_setCCRValue(TIMG8, CCR0, rightPWM);
            }
            else{
                GPIO_clearPins(GPIOB, GPIO_PIN0 | GPIO_PIN8); //both forward
                leftPWM = 399;
                rightPWM = 300;
                Timers_setCCRValue(TIMG8, CCR1, leftPWM);
                Timers_setCCRValue(TIMG8, CCR0, rightPWM);
            }
        }
        else if(command == 5){// 101, toggle slow fast
            if(fastMode){
                fastMode = 0;
                leftPWM /= 2;
                rightPWM /=2;
                Timers_setCCRValue(TIMG8, CCR1, leftPWM);
                Timers_setCCRValue(TIMG8, CCR0, rightPWM);
            }
            else{
                fastMode = 1;
                leftPWM *= 2;
                rightPWM *=2;
                Timers_setCCRValue(TIMG8, CCR1, leftPWM);
                Timers_setCCRValue(TIMG8, CCR0, rightPWM);
            }
        }
        else if(command == 6){// 110, toggle turn speed
            if(tankTurn){
                tankTurn = 0;
            }
            else{
                tankTurn = 1;
            }
        }
        else if(command == 7){// 111, stop
            GPIO_clearPins(GPIOB, GPIO_PIN15 | GPIO_PIN16); // disables motors    
        }
        
        
        
    }   
}      /// End Main Function ///  

// Add function declarations here as needed
void gpioInit(){
    
    GPIO_initDigitalInput(GPIOB, GPIO_PIN0 | GPIO_PIN1 | GPIO_PIN2);
    
    GPIO_initDigitalOutput(GPIOB, GPIO_PIN0 | GPIO_PIN8 | GPIO_PIN15 | GPIO_PIN16);
    GPIO_initDigitalOutput(GPIOB, GPIO_PIN6 | GPIO_PIN7); // PWM
    GPIO_initPeripheralFunction(GPIOB, GPIO_PIN6 | GPIO_PIN7, 5); //CCR 0 and 1 for TIMG8
    
    GPIO_setPins(GPIOB, GPIO_PIN15 | GPIO_PIN16); // enables motors
    GPIO_clearPins(GPIOB, GPIO_PIN0 | GPIO_PIN8); // sets DIR to forward (low)
}

void timerInit(){
    Timers_TimerConfig tim;
    tim.mode = TIMER_MODE_PERIODIC_UP;
    tim.clkdivratio = TIMER_CLOCK_DIVIDE_1;
    tim.clksrc = TIMER_CLOCK_BUSCLK;
    tim.clkprescale = 0;
    tim.period = 799;
    Timers_initTimer(TIMG8, &tim);
    
    Timers_CompareConfig leftPWM;
    config.ccrn = TIMER_CCR_CCR1;
    config.action = TIMER_CCR_ACTION_ZERO_SET | TIMER_CCR_ACTION_UPCOMPARE_CLEAR;
    config.value = 200; //initial value
    config.invertOutput = 0;
    Timers_initCompare(TIMG8, &leftPWM);
    
    Timers_CompareConfig rightPWM;
    config.ccrn = TIMER_CCR_CCR0;
    config.action = TIMER_CCR_ACTION_ZERO_SET | TIMER_CCR_ACTION_UPCOMPARE_CLEAR;
    config.value = 200; //initial value
    config.invertOutput = 0;
    Timers_initCompare(TIMG8, &leftPWM);
    
    Timers_startTimer(TIMG8);
    
}
// Add interrupt functions last so they are easy to find
