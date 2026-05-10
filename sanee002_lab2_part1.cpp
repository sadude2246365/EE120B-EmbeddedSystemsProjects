/*
Name & E-mail: Saqib Anees // sanee002@ucr.edu

Discussion Section: 021

Assignment: Lab #2  Exercise #1

Exercise Description: In this exercise we will convert an integer value provided by the user (via the Serial Monitor) 
to its 4-bit binary representation using the four LEDs on the TinkerCAD breadboard:
The user provides a non-negative integer in the range 0-15 via the serial monitor.
The program stores the input value. The program outputs the binary representation of the input value using the four LEDs.  

I acknowledge all content contained herein, excluding template or example code, is my own original work.

Demo Link: <https://youtu.be/jms25B9AWYU?si=r0Roa1d2PyRQrPJu> 
*/

#include <Arduino.h>

//code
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
    int inputNum = Serial.parseInt();
    
    Serial.print("INPUTTED VALUE: ");
    Serial.println(inputNum);
    Serial.println("======================================================");
  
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
      
      //prints prompt message
      Serial.println("Enter a decimal # from 0->15 for binary LED conversion.");
      
    } else
    {
      //prompt user to enter a number within the correct range only
      //if the user entered a number outside the specified range
      Serial.println("Please enter a number from 0 to 15 ONLY for binary LED conversion. thx :)");
    }	
  
    //this delays the LED sequence OUTPUT for each input reading by 1000 ms
  	delay(1000);
  }
}



 