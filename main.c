#include "stdint.h"
#include "stdbool.h"
#include <stdio.h>

#include "inc/hw_types.h"
#include "inc/hw_memmap.h"
#include "inc/hw_ints.h"
#include "driverlib/gpio.h"
#include "inc/hw_gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/timer.h"
#include "driverlib/interrupt.h"
#include "lcd.h"
#include "lib.h"

#include "driverlib/pin_map.h"
#include "driverlib/uart.h"
#include <string.h>

volatile int second, minute, hour;
volatile char clock_redraw = 0;
char clock_buffer[9];

void clock_update () {
    sprintf(clock_buffer, "%02d:%02d:%02d", hour, minute, second);
    LCD_Print(clock_buffer, 2, 1);
}

void clock_reset () {
    hour = 0;
    minute = 0;
    second = 0;

    clock_update();
}

void clock_set(uint8_t _hour, uint8_t _minute, uint8_t _second) {
    TimerDisable(TIMER0_BASE, TIMER_A);                        // stop the timer

    hour = _hour;
    minute = _minute;
    second = _second;

    TimerLoadSet(TIMER0_BASE, TIMER_A, SysCtlClockGet() - 1);  // reload the counter
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);            // clear any pending interrupt
    TimerEnable(TIMER0_BASE, TIMER_A);                         // restart
}

void timer_isr () {
    TimerIntClear(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    second++;
    if (second == 60) {
        second = 0;
        minute++;
        if (minute == 60) {
            minute = 0;
            hour++;
            if (hour == 24) {
                hour = 0;
                minute = 0;
                second = 0;
            }
        }
    }
    clock_redraw = 1;
}

void main() {
    SysCtlClockSet(SYSCTL_SYSDIV_5|SYSCTL_USE_PLL|SYSCTL_XTAL_16MHZ|SYSCTL_OSC_MAIN);

    SysCtlPeripheralEnable(SYSCTL_PERIPH_TIMER0);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_UART0);
    SysCtlPeripheralEnable(SYSCTL_PERIPH_GPIOA);

    GPIOPinConfigure(GPIO_PA0_U0RX);
    GPIOPinConfigure(GPIO_PA1_U0TX);
    GPIOPinTypeUART(GPIO_PORTA_BASE, GPIO_PIN_0 | GPIO_PIN_1);

    UARTConfigSetExpClk(UART0_BASE, SysCtlClockGet(), 9600,
        UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE | UART_CONFIG_PAR_NONE);

    IntMasterEnable();
    IntEnable(INT_TIMER0A);

    TimerConfigure(TIMER0_BASE, TIMER_CFG_PERIODIC);
    TimerLoadSet(TIMER0_BASE, TIMER_A, SysCtlClockGet() - 1);

    TimerIntEnable(TIMER0_BASE, TIMER_TIMA_TIMEOUT);
    TimerIntRegister(TIMER0_BASE, TIMER_A, timer_isr);
    TimerEnable(TIMER0_BASE, TIMER_A);

    LCD_Init();
    clock_reset();

    char buffer[32];
    char op = 0;
    char i = 0;
    while (1) {
        if (UARTCharsAvail(UART0_BASE)) {
            char c = UARTCharGet(UART0_BASE);

            if (i == 31 || c == '!' || c == '*') {
                memset(buffer, 0, sizeof(buffer));
                i = 0;
            }

            if (c != '!' && c != '*' && c != '=') {
                buffer[i++] = c;
            } else if (c == '!' || c == '*' ) {
                op = c;
            }

            UARTCharPut(UART0_BASE, c);

            if (c == '=') {
                if (op == '!') {
                    LCD_Print("                ",2,1);
                    clock_set(
                        (buffer[0] - '0') * 10 + (buffer[1] - '0'),
                        (buffer[3] - '0') * 10 + (buffer[4] - '0'),
                        (buffer[6] - '0') * 10 + (buffer[7] - '0')
                    );
                    LCD_Print(buffer, 2, 1);
                } else if (op == '*') {
                    LCD_Print("                ",1,1);
                    LCD_Print(buffer, 1, 1);
                }
            }
        }
        if (clock_redraw == 1) {
            clock_redraw = 0;
            clock_update();
        }
    }
}
