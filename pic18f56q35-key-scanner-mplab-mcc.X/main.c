 /*
 * MAIN Generated Driver File
 * 
 * @file main.c
 * 
 * @defgroup main MAIN
 * 
 * @brief This is the generated driver implementation file for the MAIN driver.
 *
 * @version MAIN Driver Version 1.0.2
 *
 * @version Package Version: 3.1.2
*/

/*
© [2026] Microchip Technology Inc. and its subsidiaries.

    Subject to your compliance with these terms, you may use Microchip 
    software and any derivatives exclusively with Microchip products. 
    You are responsible for complying with 3rd party license terms  
    applicable to your use of 3rd party software (including open source  
    software) that may accompany Microchip software. SOFTWARE IS ?AS IS.? 
    NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS 
    SOFTWARE, INCLUDING ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT,  
    MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE. IN NO EVENT 
    WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
    INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY 
    KIND WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF 
    MICROCHIP HAS BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE 
    FORESEEABLE. TO THE FULLEST EXTENT ALLOWED BY LAW, MICROCHIP?S 
    TOTAL LIABILITY ON ALL CLAIMS RELATED TO THE SOFTWARE WILL NOT 
    EXCEED AMOUNT OF FEES, IF ANY, YOU PAID DIRECTLY TO MICROCHIP FOR 
    THIS SOFTWARE.
*/
#include "mcc_generated_files/system/system.h"

/*
    Main application
*/
#define ROWS_NO     4
#define COLS_NO     4

volatile bool keyPressedFlag = false;
volatile bool keyReleased = true;
volatile uint8_t rowsBits;
volatile uint8_t colsBits;

char keyPad[ROWS_NO][COLS_NO] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};

void CLB_IRQ0_Handler(void);
void CLB_IRQ1_Handler(void);
char Decode_Key(uint8_t rBits, uint8_t cBits);
uint8_t bits_to_index(uint8_t bits);

int main(void)
{
    char keyPressed;
    
    SYSTEM_Initialize();
    
    // If using interrupts in PIC18 High/Low Priority Mode you need to enable the Global High and Low Interrupts 
    // If using interrupts in PIC Mid-Range Compatibility Mode you need to enable the Global Interrupts 
    // Use the following macros to: 

    // Enable the Global Interrupts 
    INTERRUPT_GlobalInterruptEnable(); 

    // Disable the Global Interrupts 
    //INTERRUPT_GlobalInterruptDisable(); 


    CLB1_CLB0I_SetInterruptHandler(CLB_IRQ0_Handler);
    CLB1_CLB1I_SetInterruptHandler(CLB_IRQ1_Handler);
    while(1) 
    {
        
        if(keyPressedFlag == true)
        {
            INTERRUPT_GlobalInterruptDisable();
            keyPressedFlag = false;
            INTERRUPT_GlobalInterruptEnable();
            
            keyPressed = Decode_Key(rowsBits, colsBits);
            
            printf("\n\rKey %c", keyPressed);
        }
    }     
}

void CLB_IRQ0_Handler(void)
{
    if(!keyReleased) 
        return;    
    
    rowsBits = (~(PORTCbits.RC0 | (PORTCbits.RC1 << 1) | (PORTCbits.RC3 << 2) | (PORTCbits.RC4 << 3))) & 0x0F;
    colsBits = (~(PORTDbits.RD0 | (PORTDbits.RD1 << 1) | (PORTDbits.RD2 << 2) | (PORTDbits.RD3 << 3))) & 0x0F;

    keyPressedFlag = true;
    keyReleased = false;
}
void CLB_IRQ1_Handler(void)
{
    keyReleased= true;
}

static uint8_t old_key = 0x00;

char Decode_Key(uint8_t rBits, uint8_t cBits)
{
    uint8_t r = bits_to_index(rBits);
    uint8_t c = bits_to_index(cBits);

    return keyPad[r][c];
}

uint8_t bits_to_index(uint8_t bits)
{
    uint8_t index = 0;
    
    while(bits > 1)
    {
        bits >>= 1;
        index++;
    }
    
    return index;
}
