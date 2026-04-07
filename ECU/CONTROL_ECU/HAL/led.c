#include "led.h"

void LED_Init(void) {
    SysCtlPeripheralEnable(LED_PERIPH);
    while(!SysCtlPeripheralReady(LED_PERIPH));
    GPIOPinTypeGPIOOutput(LED_PORT, LED_PIN);
    LED_Off();
}
void LED_On(void) { GPIOPinWrite(LED_PORT, LED_PIN, LED_PIN); }
void LED_Off(void) { GPIOPinWrite(LED_PORT, LED_PIN, 0); }