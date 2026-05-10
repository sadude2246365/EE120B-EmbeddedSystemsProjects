#include <Arduino.h>

/*
Name & E-mail: Saqib Anees // sanee002@ucr.edu

Discussion Section: 021

Assignment: Lab #2  Exercise #3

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

//#include <Arduino.h>

//Define digital pins here:
const int LED0 = 2;  
const int LED1 = 3;  
const int LED2 = 4;  
const int LED3 = 5;  

//7-segment display pins and implementation (change pin values if necessary):
int a = 8;
int b = 9;
int c = 11;
int d = 12;
int e = 13;
int f = 7;
int g = 6;
int dp = 10;
int LEDS[7] {a, b, c, d, e, f, g};


//Some values for a-g are provided as examples, implement the remaining a-g values corresponding to the comments below:
//1 = Segment ON, 0 = Segment OFF
int nums[17][7] {
  {1, 1, 1, 1, 1, 1, 0}, //0
  {0, 1, 1, 0, 0, 0, 0}, //1
  {1, 1, 0, 1, 1, 0, 1}, //2
  {1, 1, 1, 1, 0, 0, 1}, //3
  {0, 1, 1, 0, 0, 1, 1}, //4 		<- Implement!
  {1, 0, 1, 1, 0, 1, 1}, //5 		<- Implement!
  {1, 0, 1, 1, 1, 1, 1}, //6 		<- Implement!
  {1, 1, 1, 0, 0, 0, 0}, //7 		<- Implement!
  {1, 1, 1, 1, 1, 1, 1}, //8 		<- Implement!
  {1, 1, 1, 1, 0, 1, 1}, //9 		<- Implement!
  {1, 1, 1, 0, 1, 1, 1}, //10 (A)
  {0, 0, 1, 1, 1, 1, 1}, //11 (b)
  {1, 0, 0, 1, 1, 1, 0}, //12 (C)	<- Implement in hex!
  {0, 1, 1, 1, 1, 0, 1}, //13 (d)	<- Implement in hex!
  {1, 0, 0, 1, 1, 1, 1}, //14 (E)	<- Implement in hex!
  {1, 0, 0, 0, 1, 1, 1}, //15 (F)	<- Implement in hex!
  {0, 0, 0, 0, 0, 0, 0} //off
// a  b  c  d  e  f  g
};

//Call this function in your code to output the integer x on the 7-segment display in hex
void outNum(int x) {
  for (int i = 0; i < 7; i++) {
    if (nums[x][i] == 1) {
      digitalWrite(LEDS[i], 1);
    }
    else {
      digitalWrite(LEDS[i], 0);
    }
  }
}

void setup() 
{
  // put your setup code here, to run once:
  //pinMode to set specified LED as the OUTPUT response from the INPUT
  pinMode(LED0, OUTPUT); 
  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);

  for (int i = 0; i < 7; i++) 
  {
    pinMode(LEDS[i], OUTPUT);
  }
  
  //this opens the serial port at 9600 bps
  Serial.begin(9600);
  
  //prints prompt message
  Serial.println("Enter a decimal # from 0->15 for binary LED conversion.");
}

void loop() 
{
  // put your main code here, to run repeatedly:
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
      //calls outNum fxn with inputNum as the sending paramter
      outNum(inputNum);

      //prompt message
      Serial.println("Which bit would you like to right shift? (enter a value from 0-3)");

      //this allows us to wait until the user provides an input
      while(Serial.available() == 0) {}

      //this allows us to except an integer input called inputBit
      int inputBit = Serial.parseInt();

      Serial.print("Entered bit value: ");
      Serial.println(inputBit);

    //if the inputBit is between 0 and 3, then we can execute the if statement where the inputBit is TRUE
    if (inputBit >= 0 && inputBit <= 3) 
    {  
        //if the inputted number is given and the inputBit is within the binary representation of the number, then it is TRUE and equal to one
        if (bitRead(inputNum, inputBit) == 1) 
        {
            //LEDS are all LOW/OFF (0)
            digitalWrite(LED0, LOW);
            digitalWrite(LED1, LOW);
            digitalWrite(LED2, LOW);
            digitalWrite(LED3, LOW);
          
            if(inputBit == 3)
            {
              //we start at pin 5 for inputBit 3 because we didnt start with pin0 and pin1
              //we start with turning the LED ON/HIGH (1) for the inputtedBit
              digitalWrite(inputBit + 2, HIGH);
              delay(1000);
              
              // If the selected bit is 1, illuminate the selected LED and shift it to the right
              for (int i = inputBit; i >= 0; i--)
              {
                delay(500);
                int power = 1 << i;
                outNum(power);

                //so I implemented this to basically right shift the LED's startng by making the next bit ON and the previous bit OFF
                //I think there is another way to do this with using << for the LEDS, but this is the more basic way to essentially right
                //shift the LED's to make them do what they are suppose to do
                delay(600);
                if(i > 0)
                {
                  digitalWrite(i+1, HIGH);

                  delay(750);

                  digitalWrite(i+2, LOW);

                  delay(1000);
                }
                
              } 
            
              Serial.println("______________________________________________________________________\r\n");
              Serial.println("Enter a decimal # from 0->15 for binary LED conversion.");
            }
          
            if(inputBit == 2)
            {
              digitalWrite(inputBit + 2, HIGH);
              delay(1000);
              
            //If the selected bit is 1, illuminate the selected LED and shift it to the right
            //the right shifting occurs 3 times starting from the 3rd bit and 2nd then 1st then the rightmost bit
             for (int i = inputBit; i >= 0; i--)
              {
                delay(500);
                //right shift the bit by 1 bit
                int power = 1 << i;
                outNum(power);
           
                delay(600);
                if(i > 0)
                {
                  digitalWrite(i+1, HIGH);

                  delay(750);

                  digitalWrite(i+2, LOW);

                  delay(1000);
                }
                
              } 
            
              Serial.println("______________________________________________________________________\r\n");
              Serial.println("Enter a decimal # from 0->15 for binary LED conversion.");
            }
            if(inputBit == 1)
            {
              digitalWrite(inputBit + 2, HIGH);
              delay(1000);
              
              // If the selected bit is 1, illuminate the selected LED and shift it to the right
              for (int i = inputBit; i >= 0; i--)
              {
                delay(500);
                int power = 1 << i;
                outNum(power);
           
                delay(600);
                if(i > 0)
                {
                  digitalWrite(i+1, HIGH);

                  delay(750);

                  digitalWrite(i+2, LOW);

                  delay(1000);
                }
                
              } 
            
              Serial.println("______________________________________________________________________\r\n");

              Serial.println("Enter a decimal # from 0->15 for binary LED conversion.");
            } 
      } else
      {
        outNum(0);
        delay(500);
        digitalWrite(LED0, LOW);
        digitalWrite(LED1, LOW);
        digitalWrite(LED2, LOW);
        digitalWrite(LED3, LOW);
        delay(100);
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