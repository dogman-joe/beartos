// STM32F746ZG Register Definitions
#define RCC_BASE        0x40023800
#define RCC_AHB1ENR     (*(volatile unsigned int *)(RCC_BASE + 0x30))

// GPIOB for LEDs (PB0, PB7, PB14)
#define GPIOB_BASE      0x40020400
#define GPIOB_MODER     (*(volatile unsigned int *)(GPIOB_BASE + 0x00))
#define GPIOB_ODR       (*(volatile unsigned int *)(GPIOB_BASE + 0x14))

#define GPIOB_ENABLE    (1 << 1)

// LED Pins
#define LED_GREEN       0   // PB0 - LD1
#define LED_BLUE        7   // PB7 - LD2
#define LED_RED         14  // PB14 - LD3

void delay(volatile unsigned int count) {
    while(count--) {
        __asm__("nop");
    }
}

int main(void) {
    // Enable GPIOB clock
    RCC_AHB1ENR |= GPIOB_ENABLE;
    
    // Configure PB0 as output (Green LED)
    GPIOB_MODER &= ~(3 << (LED_GREEN * 2));  // Clear bits
    GPIOB_MODER &= ~(3 << (LED_BLUE * 2));  // Clear bits
    GPIOB_MODER |= (1 << (LED_GREEN * 2));   // Set to output mode (01)
    GPIOB_MODER |= (1 << (LED_BLUE * 2));   // Set to output mode (01)
    
    // Blink green LED
    while(1) {
        GPIOB_ODR |= (1 << LED_GREEN);   // Green LED ON
        GPIOB_ODR |= (1 << LED_BLUE);   // Green LED ON
        delay(2000000);
        
        GPIOB_ODR &= ~(1 << LED_GREEN);  // Green LED OFF
        GPIOB_ODR &= ~(1 << LED_BLUE);  // Green LED OFF
        delay(2000000);
    }
}
