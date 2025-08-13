/*
 * File:   init.c
 * Author: Erik Sarkinen
 *
 * Created on Dec. 24, 2020 10:42am
 */

#include <xc.h>
#include <stdio.h>
#include <p33fj12mc202.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

void delay_ms(int);

void init(void)
{
    int m = 0, n = 0;
   // OSCCON=0b11101111;  //Clock frequency with 4X PLL = 16 Mhz
    RPINR18 = 0b0000100100001000;   // /U1CTS = RP9 U1RX = RP8
    RPOR3 = 0b0000001100000100;     // U1TX = RP7, /U1RTS = RP6
    TRISBbits.TRISB6 = 0;       // /RTS output
    TRISBbits.TRISB7 = 0;       //TX
    TRISBbits.TRISB8 = 1;       //RX
    TRISBbits.TRISB9 = 0;       // /CTS input *OUTPUT, GOING TO TIE LOW)
    TRISBbits.TRISB10 = 0;      //Reset
    TRISBbits.TRISB11 = 0;      //SW Button
    TRISBbits.TRISB12 = 0;      //Wakeup
    TRISBbits.TRISB13 = 0;      //TX Indicate
    TRISBbits.TRISB2 = 0;       //EAN
    TRISBbits.TRISB3 = 0;       //P2_4
    TRISBbits.TRISB14 = 0;      //P2_0
    TRISBbits.TRISB15 = 0;      //Inquiry Control
    TRISBbits.TRISB4 = 0;       //Link Drop Control
    TRISBbits.TRISB5 = 0;       //Pairing Key
    
    LATBbits.LATB11 = 0;        //SW Button
    LATBbits.LATB10 = 0;        //Reset
  //  TRISBbits.TRISB15 = 0;       //INQUIRY_CONTROL for BT Classic
  //  TRISBbits.TRISB4 = 0;
   
 //   LATBbits.LATB4 = 0;     //Was LINK_DROP_CONTROL, now UART_RX_IND
    
   // LATBbits.LATB15 = 0;        //P3_1 was INQUIRY_CONTROL now UART_RX_IND. Tie it low to keep UART RX alive.
    
    LATBbits.LATB6 = 0;      //Set RTS initially to 0
    LATBbits.LATB9 = 0;     //CTS
    LATBbits.LATB15 = 1;    //Pull Inquiry Control high to stay out of Bluetooth Classic
    LATBbits.LATB4 = 1;     //Pull Link Drop high to keep BLE
    LATBbits.LATB5 = 1;     //Pull Pairing Key high to stay out of standby
    
    //LATBbits.LATB12 = 1;        //wakeup
 //   LATBbits.LATB11 = 1;        //SW button
  //  LATBbits.LATB12 = 0;        //Wakeup
   // LATBbits.LATB10 = 1;        //reset

   /* 
    LATBbits.LATB10 = 1;        //reset (active low)
    for(n = 0; n < 100; n++);
    LATBbits.LATB10 = 0;
    for(n = 0; n < 10000; n++);
    LATBbits.LATB10 = 1;        //Reset
     
    */ 
    //Set up Bluetooth  EEPROM programming   Normal
    LATBbits.LATB2 = 1;     //EAN  1           1
    LATBbits.LATB3 = 1;     //P2_4 1           1 
    LATBbits.LATB14 = 1;    //P2_0 0           1
   // for(m = 0; m < 18650; m++);
     //   for(int m = 0; m < 10000; m++);
    //} 
    /*
    LATBbits.LATB15 = 1;
    LATBbits.LATB15 = 0;         //Inquiry Control. Enter Bluetooth Classic

    //LATBbits.LATB15 = 1;
    */
   /* 
    LATBbits.LATB10 = 1;        //reset (active low)
    for(n = 0; n < 10000; n++);
    LATBbits.LATB10 = 0;
    for(n = 0; n < 10000; n++);
    LATBbits.LATB10 = 1;        //Reset
     */
    
    LATBbits.LATB11 = 1;        //SW Button
    delay_ms(40);
    LATBbits.LATB10 = 1;        //Reset
    delay_ms(500);
   // LATBbits.LATB12 = 0;        //Wakeup
    /*
    LATBbits.LATB12 = 0;        //Wakeup
    for(n = 0; n < 1000; n++);
    LATBbits.LATB12 = 1;        //Wakeup
    */
      
    U1MODEbits.UARTEN = 1;      //UART1 is enabled
    U1MODEbits.USIDL = 0;       //Continue module operation in Idle mode
    U1MODEbits.IREN = 0;        //IrDA encoder and decoder disabled
    U1MODEbits.RTSMD = 0;       //U1RTS pin in flow control mode
    U1MODEbits.UEN1 = 1;    
    U1MODEbits.UEN0 = 1;        //TX RX and BCLK pins are enabled and used, /CTS pin controlled by port latches *****DOUBLE CHECK
    U1MODEbits.WAKE = 1;
    U1MODEbits.LPBACK = 0;
    U1MODEbits.ABAUD = 0;
    U1MODEbits.URXINV = 0;      //Idle state is '0'
    U1MODEbits.BRGH = 1;        //High Speed
    U1MODEbits.PDSEL1 = 0;
    U1MODEbits.PDSEL0 = 0;      //8-bit data, no parity
    U1MODEbits.STSEL = 0;       //One stop bit
    
    U1STAbits.UTXISEL1 = 0;
    U1STAbits.UTXISEL0 = 1;     //Interrupt when the last character is shifted out of the Transmit Shift Register ****Double Check
    U1STAbits.UTXINV = 0;       //Idle State is 0
    U1STAbits.UTXBRK = 0;       //Sync Break transmission disabled or completed
    U1STAbits.UTXEN = 1;        //Transmit enabled
    U1STAbits.URXISEL1 = 0;
    U1STAbits.URXISEL0 = 0;     //Interrupt is set on when one char is in the buffer
    U1STAbits.ADDEN = 0;          //Address detect mode disabled
    U1STAbits.RIDLE = 0;        //Receiver is active
    U1STAbits.PERR = 0;         //Parity Error
    
    OSCCON = 0b0000000011000000;    //FRC 7.37 MHz
    U1BRG = 7;                      //BAUD RATE 115,200
 //   U1BRG = 95;                      //BAUD RATE 9,600
    
    IEC0bits.U1TXIE = 0;        //No transmit interrupt (We poll TRMT)
  //  IEC0bits.U1RXIE = 1;        //UART receive interrupt enabled
   // IPC2bits.U1RXIP2 = 1;
   // IPC2bits.U1RXIP1 = 1;
   // IPC2bits.U1RXIP0 = 1;       //Highest priority
    
 //  TRISBbits.TRISB10 = 0;
    TRISBbits.TRISB11 = 0;
    TRISBbits.TRISB12 = 0;
    TRISBbits.TRISB13 = 1;      //TX Indicate
    
    LATBbits.LATB11 = 1;        //SWButton High = Power On
    
    LATBbits.LATB12 = 1;        //Wakeup
 //   LATBbits.LATB10 = 1;
 //   LATBbits.LATB10 = 0;
//    for(m = 0; m < 100; m++);
  //  LATBbits.LATB10 = 1;
    
    
    //A -> D Setup
    AD1CON1bits.ADON = 0;   //ADC is disabled
    AD1CON1bits.ADSIDL = 0; //Continue operation in idle mode
    AD1CON1bits.AD12B = 0;  //10 bit
    AD1CON1bits.FORM0 = 0;
    AD1CON1bits.FORM1 = 0;  //Integer
    AD1CON1bits.SSRC0 = 1;
    AD1CON1bits.SSRC1 = 1;
    AD1CON1bits.SSRC2 = 1;  //Internal counter ends sampling and starts conversion (auto-convert)
    AD1CON1bits.ASAM = 1;   //Sampling begins immediately after last conversion
    AD1CON1bits.SAMP = 1;   //ADC sample enable bit
    
    AD1CON2bits.VCFG0 = 0;
    AD1CON2bits.VCFG1 = 0;
    AD1CON2bits.VCFG2 = 0;      //Voltage reference AVDD and AVSS
   // AD1CON2bits.CSCNA = 1;      //Scan inputs
    AD1CON2bits.CHPS0 = 0;
    AD1CON2bits.CHPS1 = 0;      //Converts CH0
    AD1CON2bits.BUFM = 0;       //Always starts filling buffer from beginning
    AD1CON2bits.SMPI0 = 1;
    AD1CON2bits.SMPI1 = 1;
    AD1CON2bits.SMPI2 = 1;
    AD1CON2bits.SMPI3 = 1;      //Interrupts at the completion of 16th conversion
    AD1CON2bits.ALTS = 0;       //Always uses channel input selects for sample A
    
    TRISAbits.TRISA0 = 1;       //Input
    AD1PCFGL = 0x0000;
    AD1CON3bits.ADRC = 1;       //ADC internal RC clock
    
 //   AD1CON3bits.SAMC = 0b00000;
  //  AD1CON3bits.ADCS = 0b000000;
    
    AD1CHS0bits.CH0SB0 = 0;
    AD1CHS0bits.CH0SB1 = 0;
    AD1CHS0bits.CH0SB2 = 0;
    AD1CHS0bits.CH0SB3 = 0;
    AD1CHS0bits.CH0SB4 = 0;
    
    AD1CHS0bits.CH0SA0 = 0;
    AD1CHS0bits.CH0SA1 = 0;
    AD1CHS0bits.CH0SA2 = 0;
    AD1CHS0bits.CH0SA3 = 0;
    AD1CHS0bits.CH0SA4 = 0;
    
    IEC0bits.AD1IE = 1;         //Interrupt request enabled
    IPC3bits.AD1IP0 = 0;
    IPC3bits.AD1IP1 = 1;
    IPC3bits.AD1IP2 = 1;        //Priority = 6   
    
    AD1CON1bits.ADON = 1;   //ADC is enabled
    
    return;
}