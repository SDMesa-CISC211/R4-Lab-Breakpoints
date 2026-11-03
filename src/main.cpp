/*******************************************************************************
  Main Source File

  Authors:
    Vito Bica
    Adrienne Milner

  File Name:
    main.cpp

  Summary:
    This file contains the "main" function for a project. It is intended to
    be used as the starting point for CISC-211 Arduino Uno R4 WiFi
    programming projects. After initializing the hardware, it will
    test the student's assembly code by calling the function multiple times
    with different inputs, and evaluating the results for each test case.
    As an added bonus, it will toggle the LED on each iteration
    to provide feedback that the code is actually running.
  
    NOTE: PC serial port MUST be set to 115200 rate.

  Description:
    The Arduino equivalent of main() is the loop() function. That function,
    along with other supporting functions, is defined in this file.
 *******************************************************************************/


// *****************************************************************************
// *****************************************************************************
// Section: Included Files
// *****************************************************************************
// *****************************************************************************

#include <Arduino.h>

// VB COMMENT:
// The ARM calling convention permits the use of up to 4 registers, r0-r3
// Define the functions and variables in the student's assembly code

extern "C"
{
    // Function signature
    extern int32_t asmFunc(int32_t, int32_t);
    // The nameStr variable is defined in the assembly code. Students will 
    // modify it in their assembly code, and we will check to see if it changed.
    extern uint32_t nameStrPtr;
    extern "C" uint32_t __lab_data_load[], __lab_data_start[], __lab_data_end[];
}

// This constructor copies the initialized data from flash to RAM before main() is called.
__attribute__((constructor))
static void lab_data_init() 
{
    uint32_t *s = __lab_data_load, *d = __lab_data_start;
    while (d < __lab_data_end) *d++ = *s++;
}


void setup() 
{
  // put your setup code here, to run once:
  // Initialize the USB Serial connection
  Serial.begin(115200);
  
  // Wait up to 30 seconds for the Serial Monitor to be opened on your PC
  while (!Serial && millis() < 30000); 

  Serial.println("--- Arduino Uno R4 Assembly Serial Port Opened ---");

}


// Toggle the state of the built-in LED instantly
void toggleLED(void)
{
    digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}




// *****************************************************************************
// *****************************************************************************
// Section: Main Entry Point
// *****************************************************************************
// *****************************************************************************
void loop(void)
{
    // Toggle the LED to show we're running a new test case
    toggleLED();

    // set the input values
    int32_t inp1 = 1;
    int32_t inp2 = 7;

    // !!!! THIS IS WHERE YOUR ASSEMBLY LANGUAGE PROGRAM GETS CALLED!!!!
    // Call our assembly function defined in file asmFunc.S
    int32_t result = asmFunc(inp1, inp2);
    
    // students should set a breakpoint in the assembly code, so execution should
    // never reach this point.
}
/*******************************************************************************
 End of File
*/

