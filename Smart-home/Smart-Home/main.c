/*
 * main_master.c
 *
 * Description: Master MCU code for Smart Home project.
 * - Takes commands from UART and sends confirmations back to UART.
 * - Reads temperature from ADC.
 * - Sends action and data commands to Slave MCU via SPI.
 */

#include "LIB/dio reg.h"
#include "LIB/bit calc.h"
#include "MCAL/GPIO/GPIO_int.h"
#include "MCAL/UART/UART_int.h"
#include "MCAL/SPI/SPI_int.h"
#include "MCAL/ADC/ADC_int.h"
#include "LIB/std_types.h"
#include <util/delay.h>
#include <stdio.h>


/* SPI Command Definitions (Master -> Slave) */
#define CMD_ROOM1_LIGHT_ON      0x01
#define CMD_ROOM1_LIGHT_OFF     0x02
#define CMD_ROOM2_LIGHT_ON      0x03
#define CMD_ROOM2_LIGHT_OFF     0x04
#define CMD_ROOM1_FAN_ON        0x10
#define CMD_ROOM1_FAN_OFF       0x11
#define CMD_DISPLAY_TEMP        0x80 // New command to tell slave next byte is temp

/* --- Function Prototypes --- */
void USART_SendString(u8* str);
void send_temperature_to_slave(void);
void display_menu_on_terminal(void);

int main(void)
{


    // 1. Peripheral Initializations
    USART_init();
    USART_slaveinit();
    SPI_MasterInit();
    ADC_init();

    // This grounds PA0 by disabling the pull-up, preventing a floating value.
       SetPinValue(PORTA, PIN0, LOW);

    // 2. Welcome Message on Serial Terminal
    _delay_ms(100); // Wait for terminal to be ready
    USART_SendString((u8*)"\r\nSmart Home Control System\r\n");
    display_menu_on_terminal();

    u8 received_char = 0;
    u32 temp_counter = 0;

    // 3. Main Superloop
    while (1)
    {
        // Check for a command from the user via UART
        if (GET_BIT(UCSRA_REG, RXC))
        {
            received_char = USART_Receive();
            USART_SendString((u8*)"\r\n");

            switch (received_char)
            {
                case '1':
                    SPI_MasterSend(CMD_ROOM1_LIGHT_ON);
                    USART_SendString((u8*)"-> Command Sent: Room 1 Light ON\r\n");
                    break;
                case '2':
                    SPI_MasterSend(CMD_ROOM1_LIGHT_OFF);
                    USART_SendString((u8*)"-> Command Sent: Room 1 Light OFF\r\n");
                    break;
                case '3':
                    SPI_MasterSend(CMD_ROOM2_LIGHT_ON);
                    USART_SendString((u8*)"-> Command Sent: Room 2 Light ON\r\n");
                    break;
                case '4':
                    SPI_MasterSend(CMD_ROOM2_LIGHT_OFF);
                    USART_SendString((u8*)"-> Command Sent: Room 2 Light OFF\r\n");
                    break;
                case '5':
                    SPI_MasterSend(CMD_ROOM1_FAN_ON);
                    USART_SendString((u8*)"-> Command Sent: Room 1 Fan ON\r\n");
                    break;
                case '6':
                    SPI_MasterSend(CMD_ROOM1_FAN_OFF);
                    USART_SendString((u8*)"-> Command Sent: Room 1 Fan OFF\r\n");
                    break;
                default:
                    USART_SendString((u8*)"-> Invalid Choice!\r\n");
                    break;
            }
            display_menu_on_terminal();
        }

        // Periodically send temperature to slave (non-blocking)
        _delay_us(100); // Small delay to prevent tight loop
        temp_counter++;
        if (temp_counter >= 50000) // Approx. every 5 seconds
        {
            send_temperature_to_slave();
            temp_counter = 0;
        }
    }
    return 0;
}

/**
 * @brief Sends a null-terminated string via UART.
 */
void USART_SendString(u8* str)
{
    while(*str != '\0')
    {
        USART_transmit(*str++);
    }
}

/**
 * @brief Reads temperature, and sends it to the slave via SPI.
 */
void send_temperature_to_slave(void)
{
    u16 adc_val = ADC_prog(ADC0);
    u8 temp_C = (u8)(((u32)adc_val * 500UL) / 1024UL);

    // --- Add these debug prints ---
    u8 debug_str[32];
    sprintf(debug_str, "\r\nDEBUG: ADC=%u, Temp=%uC\r\n", adc_val, temp_C);
    USART_SendString(debug_str);
    // --- End of debug prints ---

    // 1. Send the command
    SPI_MasterSend(CMD_DISPLAY_TEMP);
    _delay_ms(1);
    // 2. Send the actual temperature value
    SPI_MasterSend(temp_C);
}

/**
 * @brief Displays the control menu on the serial terminal.
 */
void display_menu_on_terminal(void)
{
    USART_SendString((u8*)"\r\n--- MENU ---\r\n");
    USART_SendString((u8*)"1: R1 Light ON   | 2: R1 Light OFF\r\n");
    USART_SendString((u8*)"3: R2 Light ON   | 4: R2 Light OFF\r\n");
    USART_SendString((u8*)"5: R1 Fan ON     | 6: R1 Fan OFF\r\n");
    USART_SendString((u8*)"Enter choice: ");
}
