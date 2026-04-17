<!-- Please do not change this html logo with link -->

<a target="_blank" href="https://www.microchip.com/" id="top-of-page">
   <picture>
      <source media="(prefers-color-scheme: light)" srcset="images/mchp_logo_light.png" width="350">
      <source media="(prefers-color-scheme: dark)" srcset="images/mchp_logo_dark.png" width="350">
      <img alt="Microchip Technologies Inc." src="https://www.microchip.com/content/experience-fragments/mchp/en_us/site/header/master/_jcr_content/root/responsivegrid/header/logo.coreimg.100.300.png/1605828081463/microchip.png">
   </picture>
</a>

# Key Scanner — Use Case for CLB Using the PIC18F56Q35 Microcontroller With MCC Melody

This repository provides an MPLAB® X project showcasing the implementation of a key scanner using the Configurable Logic Block (CLB), Timer0 (TMR0) and Timer1 (TMR1) peripherals. This implementation supports input from a 4x4 keypad.

The CLB peripheral is a collection of logic elements that can be programmed to perform a wide variety of digital logic functions. The logic function may be completely combinatorial, sequential, or a combination of the two, enabling users to incorporate hardware-based custom logic into their applications.


## Related Documentation

More details and code examples on the PIC18F56Q35 can be found at the following links:

- [PIC18F56Q35 Product Page](https://www.microchip.com/en-us/product/PIC18F56Q35?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_PIC18-Q35&utm_content=pic18f56q35-key-scanner-mplab-mcc-github&utm_bu=MCU08)
- [PIC18F56Q35 Code Examples on Discover](https://mplab-discover.microchip.com/v2?dsl=PIC18F56Q35)
- [PIC18F56Q35 Code Examples on GitHub](https://github.com/microchip-pic-avr-examples/?q=PIC18F56Q35)
- [CLB Peripheral Page](https://www.microchip.com/en-us/products/microcontrollers/8-bit-mcus/peripherals/system-flexibility/clb)
- [Online, Standalone CLB Configuration Tool](https://logic.microchip.com/clbsynthesizer/)


## Software Used

- [MPLAB® X IDE v6.30 or newer](https://www.microchip.com/en-us/tools-resources/develop/mplab-x-ide?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_PIC18-Q35&utm_content=pic18f56q35-key-scanner-mplab-mcc-github&utm_bu=MCU08) or [MPLAB® Tools for VS Code®](https://www.microchip.com/en-us/tools-resources/develop/mplab-tools-vs-code?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_PIC18-Q35&utm_content=pic18f56q35-key-scanner-mplab-mcc-github&utm_bu=MCU08)
- [MPLAB® XC8 v3.10 or newer](https://www.microchip.com/en-us/tools-resources/develop/mplab-xc-compilers?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_PIC18-Q35&utm_content=pic18f56q35-key-scanner-mplab-mcc-github&utm_bu=MCU08)
- [PIC18F-Q_DFP v1.30.487 or newer](https://packs.download.microchip.com/)

## Hardware Used

- The [PIC18F56Q35 Curiosity Nano Development board](https://www.microchip.com/en-us/development-tool/EV55P36A?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_PIC18-Q35&utm_content=pic18f56q35-key-scanner-mplab-mcc-github&utm_bu=MCU08) is used as a test platform
    <br><img src="images/pic18f56q35-cnano.png" width="700">

- [Curiosity Nano Base for Click boards™](https://www.microchip.com/en-us/development-tool/AC164162?utm_source=GitHub&utm_medium=TextLink&utm_campaign=MCU8_PIC18-Q35&utm_content=pic18f56q35-key-scanner-mplab-mcc-github&utm_bu=MCU08)
    <br><img src="images/cnano-adapter.png" width="500">

- 4x4 Keypad
    <br><img src="images/keypad-image.png" width="400">


## Operation

To program the Curiosity Nano board with this MPLAB X project, follow the steps provided in the [How to Program the Curiosity Nano Board](#how-to-program-the-curiosity-nano-board) chapter.<br><br>

## Concept

This example demonstrates the capabilities of the CLB, a Core Independent Peripheral (CIP), that is used to scan rows, debounce columns and generate an interrupt when a valid key press is detected on the keypad. The decoded key is then sent on serial port using the Enhanced Universal Synchronous Asynchronous Receiver Transmitter (EUSART) peripheral.

### Schematic

The schematic of the keypad used is shown in the figure below. The 16 keys are arranged as four rows and four columns. Instead of providing a dedicated wire for each key, the keypad is accessed using eight shared signal lines: R0-R3 for the rows and C0-C3 for the columns. Each key is a switch that connects one row line to one column line when pressed. A typical scanning approach drives one row at a time while reading the columns inputs, allowing the microcontroller to determine which row-column intersection is closed and identify the pressed key.
<br><img src="images/keypad-diagram.png" width="500">

### CLB Implementation

The scanning mechanism is implementated in hardware using the CLB peripheral and it is shown in the figure below. The CLB continuously scans the four row lines and debounces the four columns inputs, and raises an interrupt when it has detected a valid key press.
<br><img src="images/mcc_clb_circuit.png" width="1000">


A 4-bit ring counter is used to cycle through the four rows and drive them low one by one. The TMR0 peripheral, configured for a 25 ms overflow period, is used to set the scan rate, resulting in a 100 ms period for a full scan of all four lines. The CLB `CLBOUTL0`-`CLBOUTL1` and `CLBOUTL3`-`CLBOUTL4` outputs are connected to the RC0-RC1 and RC3-RC4 pins of the MCU to implement row selection. The CLB also controls the output-enable state of each row pin using the internal `TRISC0`-`TRISC1` and `TRISC3`-`TRISC4` CLB output ports. Using this implementation, only one row is actively driven low at a certain time, while the remaining rows are tri-stated, meaning their output buffer is disabled and they act as inputs. The internal weak pull-ups are enabled on these pins so that, when a row is tri-stated (`TRISCx` is logic '0'), it is held at a stable logic '1' by the pull-up resistor. When a row is selected for scanning (`TRISCx` is logic '1'), the CLB enables the output buffer and drives the pin low. The weak pull-up is automatically disabled if the pin is configured as an output.

The four keypad column lines are connected to the RD0-RD3 pins of the MCU and are routed internally via Peripheral Pin Select (PPS) to the CLB `CLBIN0PPS`-`CLBIN3PPS` inputs. The internal weak pull-ups are also enabled for these pins, meaning that their idle state is logic '1'. When a key on the currently-driven row is pressed, it connects that row to a column line, pulling the corresponding column low.


A debouncing mechanism is implemented for each column line as is it shown below. TMR1 overflow is used as the enable signal, configured for 15 ms, which defines the debounce interval. The first flip-flop stores the state of the input from the previous samples and the second flip-flop stores the state from two samples ago. The current input and both stored values are then combined using an OR gate. The buttons are active-low, so the output remains 1 in the idle state and transitions to 0 when a valid key is detected. 
<br><img src="images/debouncing_circuit.png" width="1000">

The debounced column signals are combined using the AND gate so the CLB can generate a single event when any column is asserted. Because the columns are active-low, the four column signals are first combined and then inverted so that a column going low produces a rising edge. The rising edge is used to trigger a CLB interrupt using the `CLB_IRQ0` port. Additionally, Timer4 (TMR4) and `CLB_IRQ1` are used to implement an event lockout to ensure that a single keypress does not generate multiple accepted key events. When a debounced column assertion is detected, TMR4RST resets and starts TMR4, which is configured for 100 ms. A rising edge detector produces a single pulse on entry into the key pressed state, setting the flip-flop to latch the event which drives the `CLB_IRQ1`. While the flip-flop remains set, additional presses do not generate further IRQ1 events. When TMR4 overflows, its output resets the flip-flop, generating `CLB_IRQ1` and re-arming detection for subsequent key presses.

When a CLB interrupt occurs, the callback function (CLB_IRQ0_Handler) reads the current states of the row pins (RC0-RC1 and RC3-RC4) and column pins (RD0-RD3) into two 4-bit masks. Because the keypad signals are active-low, the masks are inverted so that the active row/column becomes a logic '1' in the corresponding bit position. The callback also sets a flag to notify that a key event occurred.
```
void CLB_IRQ0_Handler(void)
{
    rowsBits = (~(PORTCbits.RC0 | (PORTCbits.RC1 << 1) | (PORTCbits.RC3 << 2) | (PORTCbits.RC4 << 3))) & 0x0F;
    colsBits = (~(PORTDbits.RD0 | (PORTDbits.RD1 << 1) | (PORTDbits.RD2 << 2) | (PORTDbits.RD3 << 3))) & 0x0F;
   
    
    keyPressedFlag = true;
}
```

In the main loop, after a key pressed event, the captured masks for rows and columns are used to decode the actual key that was pressed. The masks are converted into row/column indices and used to access a look-up table (LUT) that maps each row/column intersection to its corresponding character. The decoded character is transmitted on the serial port using the EUSART2 peripheral.
```
char keyPad[ROWS_NO][COLS_NO] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};
```

Other keypads may also be used; in this case, the debouncing interval and scan rate must be adjusted to align with the new requirements.

<br>

## Setup 

The following peripheral and clock configurations are set up using MPLAB Code Configurator (MCC) Melody for the PIC18F56Q35:

1. Configurations Bits:
    - CONFIG1:
        - External Oscillator Selection: Oscillator not enabled
        <br><img src="images/mcc_config_bits_1.png" width="500">
    - CONFIG3:
        - Brown-out Reset Enable bits: Brown-out Reset disabled
        <br><img src="images/mcc_config_bits_3.png" width="500">
    - CONFIG5:
        - WDT operating mode bits: WDT Disabled; SEN is ignored
        <br><img src="images/mcc_config_bits_5.png" width="500">

2. Clock Control:
    - Clock Source: HFINTOSC
    - HF Internal Clock: 32_MHz
    - Clock Divider: 2
    <br><img src="images/mcc_clock_control.png" width="500">

3. CLB Synthesizer Library:
    - Clock Divider: 2
    - Clock Selection: HFINTOSC
    <br><img src="images/mcc_clb_library.png" width="500"> 

4. CLB1:
    - Enable CLB: Enabled
    - Generate ISR: Enabled
    <br><img src="images/mcc_clb.png" width="500"> 

5. TMR0:
    - Timer Enable: Enabled
    - Timer Mode: 8-bit
    - Clock Source: FOSC/4
    - Prescaler: 1:512
    - Requested Period: 25 ms
    <br><img src="images/mcc_tmr0.png" width="500">  

6. TMR1:
    - Timer Enable: Enabled
    - Clock Source: FOSC/4
    - Requested Period: 15 ms
    <br><img src="images/mcc_tmr1.png" width="500">

7. TMR4:
    - Timer Enable: Enabled
    - Control Mode: Roll over pulse
    - Start/Reset Option: Resets at rising TMR4_ers
    - Clock Source: FOSC/4
    - Prescaler: 1:128
    - Postscaler: 1:16
    - Requested Period: 100 ms
    <br><img src="images/mcc_tmr4.png" width="500">

8. UART2:
   - Enable Receive: Enabled
   - Enable Transmit: Enabled
   - Enable UART: Enabled
   - Request Baudrate: 115200
   - Redirect Printf to UART: Enabled
     <br><img src="images/mcc_eusart2plib.png" width="500"> 
     <br><img src="images/mcc_uart2.png" width="500">

9. CRC:
    - Auto-configured by the CLB

10. Pin Grid View:
    - CLBPPSOUT0: RC0 (R0)
    - CLBPPSOUT1: RC1 (R1)
    - CLBPPSOUT2: RC3 (R2)
    - CLBPPSOUT3: RC4 (R3)
    - CLBIN0PPS: RD0 (C0)
    - CLBIN1PPS: RD1 (C1)
    - CLBIN2PPS: RD2 (C2)
    - CLBIN3PPS: RD3 (C3)
    - EUSART2 RX2: RB5
    - EUSART2 TX2: RB4
    <br><img src="images/mcc_pin_grid_view.png" width="700"> 
    <br><img src="images/mcc_pins.png" width="700"> 

<br>

## Demo

Different key presses can be observed in the next demonstration.
<br><img src="images/demo.gif" width="600"> 


## Summary

This example demonstrates the capabilities of the CLB, a CIP that can be used to scan a 4x4 keypad matrix.
<br>

##  How to Program the Curiosity Nano Board

This chapter demonstrates how to use the MPLAB X IDE to program a PIC® device with an `Example_Project.X`. This is applicable to other projects.

1.  Connect the board to the PC.

2.  Open the `Example_Project.X` project in MPLAB X IDE.

3.  Set the `Example_Project.X` project as main project.
    <br>Right click the project in the **Projects** tab and click **Set as Main Project**.
    <br><img src="images/Program_Set_as_Main_Project.png" width="600">

4.  Clean and build the `Example_Project.X` project.
    <br>Right click the `Example_Project.X` project and select **Clean and Build**.
    <br><img src="images/Program_Clean_and_Build.png" width="600">

5.  Select **PICxxxxx Curiosity Nano** in the Connected Hardware Tool section of the project settings:
    <br>a. Right click the project and click **Properties**.
    <br>b. Click the arrow under the Connected Hardware Tool.
    <br>c. Select **PICxxxxx Curiosity Nano** (click the **SN**), click **Apply** and then click **OK**.
    <br><img src="images/Program_Tool_Selection.png" width="600">

6.  Program the project to the board.
    <br>Right click the project and click **Make and Program Device** or directly press the specific button.
    <br><img src="images/Program_Make_and_Program_Device.png" width="600">

<br>

- - - 
## Menu
- [Back to Top](#key-scanner--use-case-for-clb-using-the-pic18f56q35-microcontroller-with-mcc-melody)
- [Back to Related Documentation](#related-documentation)
- [Back to Software Used](#software-used)
- [Back to Hardware Used](#hardware-used)
- [Back to Operation](#operation)
- [Back to Concept](#concept)
- [Back to Setup](#setup)
- [Back to Demo](#demo)
- [Back to Summary](#summary)
- [Back to How to Program the Curiosity Nano Board](#how-to-program-the-curiosity-nano-board)