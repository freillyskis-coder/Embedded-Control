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
    sysInit();
    gpioInit();
    timerInit();

    int16_t leftPWM = 399;
    int16_t rightPWM = 399;
    uint8_t command;
    uint8_t tankTurn = 1;
    uint8_t fastMode = 0;

    while(1) {
        command = (GPIO_readPins(GPIOB, GPIO_PIN1) != 0) << 0; //bit 0
        command |= (GPIO_readPins(GPIOB, GPIO_PIN2) != 0) << 1; //bit 1
        command |= (GPIO_readPins(GPIOB, GPIO_PIN3) != 0) << 2; //bit 2
        

        if(command == 0) {
            // No IR command: keep the previous motor state.
        } else if(command == 1) { //001, forward
            GPIO_setPins(GPIOB, GPIO_PIN15 | GPIO_PIN16);
            GPIO_clearPins(GPIOB, GPIO_PIN0 | GPIO_PIN8);
            leftPWM = (fastMode + 1) * 399;
            rightPWM = (fastMode + 1) * 399;
            Timers_setCCRValue(TIMG8, TIMER_CCR_CCR1, leftPWM);
            Timers_setCCRValue(TIMG8, TIMER_CCR_CCR0, rightPWM);
        } else if(command == 2) { //010, backward
            GPIO_setPins(GPIOB, GPIO_PIN15 | GPIO_PIN16);
            GPIO_setPins(GPIOB, GPIO_PIN0 | GPIO_PIN8);
            leftPWM = 399;
            rightPWM = 399;
            Timers_setCCRValue(TIMG8, TIMER_CCR_CCR1, leftPWM);
            Timers_setCCRValue(TIMG8, TIMER_CCR_CCR0, rightPWM);
        } else if(command == 3) {// 011, left
            GPIO_setPins(GPIOB, GPIO_PIN15 | GPIO_PIN16);
            if(tankTurn) {
                GPIO_clearPins(GPIOB, GPIO_PIN0);
                GPIO_setPins(GPIOB, GPIO_PIN8);
                leftPWM = 199 * (fastMode + 1);
                rightPWM = 199 * (fastMode + 1);
            } else {
                GPIO_clearPins(GPIOB, GPIO_PIN0 | GPIO_PIN8);
                leftPWM = 300;
                rightPWM = 399;
            }
            Timers_setCCRValue(TIMG8, TIMER_CCR_CCR1, leftPWM);
            Timers_setCCRValue(TIMG8, TIMER_CCR_CCR0, rightPWM);
        } else if(command == 4) {// 100, right
            GPIO_setPins(GPIOB, GPIO_PIN15 | GPIO_PIN16);
            if(tankTurn) {
                GPIO_clearPins(GPIOB, GPIO_PIN8);
                GPIO_setPins(GPIOB, GPIO_PIN0);
                leftPWM = 199 * (fastMode + 1);
                rightPWM = 199 * (fastMode + 1);
            } else {
                GPIO_clearPins(GPIOB, GPIO_PIN0 | GPIO_PIN8);
                leftPWM = 399;
                rightPWM = 300;
            }
            Timers_setCCRValue(TIMG8, TIMER_CCR_CCR1, leftPWM);
            Timers_setCCRValue(TIMG8, TIMER_CCR_CCR0, rightPWM);
        } else if(command == 5) {// 101, toggle slow fast
            if(fastMode) {
                fastMode = 0;
                leftPWM /= 2;
                rightPWM /= 2;
            } else {
                fastMode = 1;
                leftPWM *= 2;
                rightPWM *= 2;
            }
            delay_cycles(32e5*5);
            Timers_setCCRValue(TIMG8, TIMER_CCR_CCR1, leftPWM);
            Timers_setCCRValue(TIMG8, TIMER_CCR_CCR0, rightPWM);
        } else if(command == 6) {// 110, toggle turn speed
            tankTurn = !tankTurn;
            delay_cycles(32e5*5);
        } else if(command == 7) {// 111, stop
            GPIO_clearPins(GPIOB, GPIO_PIN15 | GPIO_PIN16);
        }

        printf("command: %u%u%u tankTurn: %u \tfastMode: %u\tleftPWM: %u\trightPWM: %u\t\n", (command >> 2) & 1u, (command >> 1) & 1u, command & 1u,tankTurn, fastMode,leftPWM, rightPWM);
        
        delay_cycles(320000);
    }
}      /// End Main Function ///  

// Add function declarations here as needed
void gpioInit(){
    GPIO_initDigitalInput(GPIOB, GPIO_PIN1 | GPIO_PIN2 | GPIO_PIN3); //reading input pins
    GPIO_setInternalResistor(GPIOB, GPIO_PIN1 | GPIO_PIN2 | GPIO_PIN3, GPIO_PULL_DOWN);
    
    GPIO_initDigitalOutput(GPIOB, GPIO_PIN0 | GPIO_PIN8 | GPIO_PIN15 | GPIO_PIN16); //direction and enabling pins
    GPIO_initDigitalOutput(GPIOB, GPIO_PIN6 | GPIO_PIN7); // PWM
    GPIO_initPeripheralFunction(GPIOB, GPIO_PIN6 | GPIO_PIN7, 5); //CCR 0 and 1 for TIMG8
    
    GPIO_setPins(GPIOB, GPIO_PIN15 | GPIO_PIN16); // enables motors
    GPIO_clearPins(GPIOB, GPIO_PIN0 | GPIO_PIN8); // sets left motor DIR forward (low)
}

void timerInit(){
    Timers_TimerConfig tim;
    tim.mode = TIMER_MODE_PERIODIC_UP;
    tim.clkdivratio = TIMER_CLOCK_DIVIDE_1;
    tim.clksrc = TIMER_CLOCK_BUSCLK;
    tim.clkprescale = 0;
    tim.period = 799;
    Timers_initTimer(TIMG8, &tim);
    
    Timers_CompareConfig config;
    config.ccrn = TIMER_CCR_CCR1;
    config.action = TIMER_CCR_ACTION_ZERO_SET | TIMER_CCR_ACTION_UPCOMPARE_CLEAR;
    config.value = 200; //initial value
    config.invertOutput = 0;
    Timers_initCompare(TIMG8, &config);
    
    config.ccrn = TIMER_CCR_CCR0;
    config.action = TIMER_CCR_ACTION_ZERO_SET | TIMER_CCR_ACTION_UPCOMPARE_CLEAR;
    config.value = 200; //initial value
    config.invertOutput = 0;
    Timers_initCompare(TIMG8, &config);
    
    Timers_startTimer(TIMG8);
    
}
// Add interrupt functions last so they are easy to find


