#include "stm32f4xx.h"

void EXTI0_IRQHandler(void) {
    // Handle joystick button press interrupt
    if (EXTI->PR & EXTI_PR_PR0) {
        // Clear the interrupt flag
        EXTI->PR |= EXTI_PR_PR0;
        // Code to handle joystick movements or servo control
    }
}

void setup(void) {
    // Configure GPIO for joystick input
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
    GPIOA->MODER &= ~GPIO_MODER_MODER0; // Set PA0 as input

    // Configure External Interrupt
    SYSCFG->EXTICR[0] |= SYSCFG_EXTICR1_EXTI0_PA; // Select PA0 as EXTI0 source
    EXTI->IMR |= EXTI_IMR_MR0; // Unmask EXTI0
    EXTI->FTSR |= EXTI_FTSR_TR0; // Falling trigger selection

    NVIC_EnableIRQ(EXTI0_IRQn); // Enable EXTI0 interrupt in NVIC
}

int main(void) {
    setup();

    while (1) {
        // Main loop - idle or handle other tasks
    }
}
