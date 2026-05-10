/*
Name & E-mail: Saqib Anees // sanee002@ucr.edu

Discussion Section: 021

Assignment: Lab #2  Exercise #2

Exercise Description: The user uses the serial monitor to input a number from 0-15.
The system stores the input value.
The system outputs the binary representation of the input value using the four LEDs.
The system prompts the user to select a bit from the LED output.
The user inputs a value from 0-3, representing which bit to select.
If the value of the selected bit is ‘1’:
The system illuminates the bit (LED) selected and turns off any others that are on.
The system shifts the bit to the right by one bit until it reaches the right-most bit.
If the value of the selected bit is ‘0’:
Nothing happens (the program automatically loops back to the beginning)

I acknowledge all content contained herein, excluding template or example code, is my own original work.

Demo Link: 
*/

#include <Arduino.h>


//declare variables (4 LED pins)
const int LED0 = 2;  
const int LED1 = 3;  
const int LED2 = 4;  
const int LED3 = 5;  

void setup() {
  //pinMode to set specified LED as the OUTPUT response from the INPUT
  pinMode(LED0, OUTPUT); 
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);
 
  //this opens the serial port at 9600 bps
  Serial.begin(9600);
  
  //prints prompt message
  Serial.println("Enter a decimal # from 0->15 for binary LED conversion.");
}

void loop() 
{
  //loop continues to check is there is a serial number that is more than 0
  
  while(Serial.available() > 0)
  {
  
    //assign inputted number to variable

    while(Serial.available() == 0) {}
 
    int inputNum = Serial.parseInt();
    
    Serial.print("INPUTTED VALUE: ");
    Serial.println(inputNum);

    Serial.print("Entered value in hex: ");

    Serial.println(inputNum, HEX);
    Serial.println();
  
    //if number input is 0-15, execute the following code
    if(inputNum >=0 && inputNum <= 15)
    {
      //use digitalWrite() and bitRead() to determine if the
      //given number MSB correlates to the position in our 4-bit LED output
      //if the MSB is 0, then the LED is LOW(0) => LED OFF
      //if the MSB is 1, then the LED is HIGH(1)=> LED ON 
      digitalWrite(LED0, bitRead(inputNum, 0));
      digitalWrite(LED1, bitRead(inputNum, 1));
      digitalWrite(LED2, bitRead(inputNum, 2));
      digitalWrite(LED3, bitRead(inputNum, 3));


      Serial.println("Which bit would you like to right shift? (enter a value from 0-3)");

      while(Serial.available() == 0) {}

      int inputBit = Serial.parseInt();

      Serial.print("Entered bit value: ");
      Serial.println(inputBit);

    if (inputBit >= 0 && inputBit <= 3) 
    {  
      
        if (bitRead(inputNum, inputBit) == 1) 
        {
            
            digitalWrite(LED0, LOW);
            digitalWrite(LED1, LOW);
            digitalWrite(LED2, LOW);
            digitalWrite(LED3, LOW);
          
            if(inputBit == 3)
            {
              digitalWrite(inputBit + 2, HIGH);
              delay(1000);
              
              // If the selected bit is 1, illuminate the selected LED and shift it to the right
              for (int i = 0; i < inputBit; i++)
              {
                digitalWrite((inputBit+1)-i, HIGH);
                
                delay(1000);
                
                digitalWrite((inputBit+2)-i, LOW);
                
                delay(1000);
                
                inputNum = inputNum >> 1;
                
                delay(1000);
              }
              Serial.println("______________________________________________________________________\r\n");
              Serial.println("Enter a decimal # from 0->15 for binary LED conversion.");
            }
          
            if(inputBit == 2)
            {
              digitalWrite(inputBit + 2, HIGH);
              delay(1000);
              
              // If the selected bit is 1, illuminate the selected LED and shift it to the right
              for (int i = 0; i < inputBit; i++)
              {
                digitalWrite((inputBit+1)-i, HIGH);
                
                delay(1000);
                
                digitalWrite((inputBit+2)-i, LOW);
                
                delay(1000);
                
                inputNum = inputNum >> 1;
                
                delay(1000);
              } 
              Serial.println("______________________________________________________________________\r\n");
              Serial.println("Enter a decimal # from 0->15 for binary LED conversion.");
            }
            if(inputBit == 1)
            {
              digitalWrite(inputBit + 2, HIGH);
              delay(1000);
              
              // If the selected bit is 1, illuminate the selected LED and shift it to the right
              for (int i = 0; i < inputBit; i++)
              {
                digitalWrite((inputBit+1)-i, HIGH);
                
                delay(1000);
                
                digitalWrite((inputBit+2)-i, LOW);
                
                delay(1000);
                
                inputNum = inputNum >> 1;
                
                delay(1000);            
              } 
              Serial.println("______________________________________________________________________\r\n");

              Serial.println("Enter a decimal # from 0->15 for binary LED conversion.");
            } 
            if(inputBit == 0)
            {
              Serial.println("______________________________________________________________________\r\n");

              Serial.println("Enter a decimal # from 0->15 for binary LED conversion.");
            }
      } else
      {
        Serial.println("Value of the selected bit is ‘0’. Program will restart . . . ");
        Serial.println("______________________________________________________________________\r\n");
        Serial.println("Enter a decimal # from 0->15 for binary LED conversion.");
      }

    } else
    {
      Serial.println("Please enter a bit in the range 0=>3 ONLY please after reentering the same decimal number. thx  :/");
      Serial.println("______________________________________________________________________\r\n");
      Serial.println("Enter a decimal # from 0->15 for binary LED conversion.");
    }
      
      delay(1000);
    } else 
    {
      Serial.println("Please enter a decimal number (0=>15) ONLY please. thx :) ");
    }
  }
}

 

 