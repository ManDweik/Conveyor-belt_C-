#include <Servo.h>
#include <IRremote.hpp>
Servo myservo;

/////////////////////////////////////////
//These are pins to turn the 2 gear motors on, one is cw,
//and the other ccw. This is the link to the YouTube
//video that helped me to understand it: 
//https://www.youtube.com/watch?v=GPVC84D5ULw&list=LL&index=2&t=330s
const int in1 = 4;
const int in2 = 2;
const int enA = 5;


const int in3 = A0;
const int in4 = A1;
const int enB = 3;
///////////////////////////////////////////

const int receiverPin = 9;
const int echoPin = 12;
const int trigPin = 13;

static int State =0;

const int REDPIN = 7;
//const int BLUEPIN = ; no need
const int GREENPIN = 8;

//The reason for commenting the following two lines is explained below
//unsigned long lastRemoteTime = 0;
//const int remoteDelay = 1500;


 
void setup()
{
  IrReceiver.begin(receiverPin); // Start the receiver
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
   pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(enA, OUTPUT);
  
  
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(enB, OUTPUT);
  

   myservo.attach(6);//the micro servo 
   myservo.write(0); // sitting up the servo to 0
  
  pinMode(REDPIN, OUTPUT);
  pinMode(GREENPIN, OUTPUT);
//  pinMode(BLUEPIN, OUTPUT);
  
  red(); // Start with red LED because motors are stopped
  Serial.begin(9600);
 
  
}

void loop()
{
  
  /*
  This code does not resolve the issue of duplicate remote readings 
  that occurs when a button is held down for an extended period.
  However, after discussing this problem with Dr. Bob, he advised
  me to try use time logic; the details in the code below.
  
   if (IrReceiver.decode())
  {
     State = IrReceiver.decodedIRData.command;
    Serial.println(State);
    IrReceiver.resume();
  }
 */
  
  
  
  
  /*
  This code didn't work either; the problem persists.
  
  // Check if a button signal was received from the remote
if (IrReceiver.decode())
{
  // Store the current running time of the Arduino in milliseconds
  unsigned long currentTime = millis();

  // Prevent multiple readings caused by holding the button
  // Only accept a new command if enough time has passed
  if (currentTime - lastRemoteTime > remoteDelay)
  {
    // Save the button number from the remote control
    State = IrReceiver.decodedIRData.command;

    // Print the button value to the Serial Monitor
    Serial.println(State);

    // Update the time of the last accepted button press
    lastRemoteTime = currentTime;
  }

  // Prepare the IR receiver to accept the next signal
  IrReceiver.resume();
}
  
  */
  
  
  
  
  //Finally, this solution works! I know there is no need to explain all these steps in such detail, 
  //but this particular section of the code really wore me out, and I wanted to share a bit of that experience.
  //The solution, as it turns out, was right there in the Arduino tutorials for IR receivers available online.
  if (IrReceiver.decode())
{
  // IRDATA_FLAGS_IS_REPEAT is a built-in feature
  // in the IRremote library that detects when
  // the remote button is being held down.
  // This prevents the same command from running twice.
  
  if (IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT)
  {
    IrReceiver.resume();
    return;
  }

  State = IrReceiver.decodedIRData.command;

  Serial.println(State);

  IrReceiver.resume();
}

   float distance = getDistanceINCH();
  //calling the Ping Sensor function

  Serial.print(distance);
  Serial.println(" in");
  
  //switch statement determines the number of containers
  //to be filled,based on the number pressed on the remote control.
  switch(State)
  {
   case 12: //12 is 1
     State = 0; 
    // Reset the state immediately 
    //to prevent the same command from running again
      fillContainers(1);
      break;

   case 24: //24 is 2 etc..
    State = 0;
      fillContainers(2);
      break;

   case 94:
    State = 0;
      fillContainers(3);
      break;

   case 8:
    State = 0;
      fillContainers(4);
      break;
    
    case 28: // Button 5
  State = 0;
  fillContainers(5);
  break;

case 90: // Button 6
  State = 0;
  fillContainers(6);
  break;
   }
}


//The for loop will run according to
//the number of containers the user needs
  void fillContainers(int NUM_Container)
  {

  for(int i=0; i<NUM_Container; i++)
  {
    float distance = getDistanceINCH();
    
    while (distance == 0 || distance > 2)
     {
       Serial.println("Motor ON");
      
       Motor_Gear_ON(); // Turning the gear motor on
       distance = getDistanceINCH();  // update distance while motor is running
   
       Serial.print(distance); //print the dis again
       Serial.println(" in");
      
      
     }

  Motor_Gear_OFF();  // Turning the gear motor off
  
  delay(1300); 
  
    servoF(); //Turning the servo motor (Opening the Gate) for 1 sec.
   delay(1000);
    
   Motor_Gear_ON();
   
   delay(600);
  Motor_Gear_OFF();
  State = 0; // Reset the remote's state
     
  }
 }
  
      

    void Motor_Gear_ON()
  {
        green();   // Green LED ON when motors are running
        digitalWrite(in1, HIGH);//Counter-clockwise
  digitalWrite(in2, LOW);
  analogWrite(enA, 100);
  
    
  digitalWrite(in3, LOW);//Clockwise
  digitalWrite(in4, HIGH);
 
  analogWrite(enB, 100);
  }
  

void Motor_Gear_OFF()
{
  analogWrite(enA, 0);
  analogWrite(enB, 0);

  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
  
  red(); // Red LED ON when motors are stopped
}



void servoF() //Turning the servo motor (Opening the Gate)
{            //for 0.9 sec and 63 degree

 
      myservo.write(63);
    delay(900);
    myservo.write(0);
}


void green()
{
    digitalWrite(REDPIN, LOW);
  digitalWrite(GREENPIN, HIGH);

}

void red()
{
    digitalWrite(REDPIN, HIGH);
  digitalWrite(GREENPIN, LOW);

}
  

/* 
  The original ultrasonic sensor code explained in class did not work well
  for this project because the conveyor belt moves very fast. 

  The old code could not handle the speed of the moving containers, which
  caused many containers to pass without being detected correctly.

  This improved version takes multiple readings, removes invalid values,
  and calculates the average distance to make the sensor readings more
  stable and reliable for the fast conveyor system.
  
  Most of this code was obtained from this website;
  
  //https://zbotic.in/hc-sr04-accuracy-improving-ultrasonic-distance-readings/?srsltid=AfmBOop3hIgzvHaIsJeBsT-xlHNHiFGXm8lrnq_kmSDk2grLSfJew-Kx&utm_source=chatgpt.com
  
  subsequently,ChatGPT helped me develop it to become highly effective for this project.
*/

float getDistanceINCH()
{
  // Array to store valid distance readings
  float readings[5];

  // Counter for how many valid readings were collected
  int count = 0;

  // Take 5 readings from the ultrasonic sensor
  for (int i = 0; i < 5; i++)
  {
    // Clear the trigger pin
    digitalWrite(trigPin, LOW);
    delayMicroseconds(5);

    // Send a 10 microsecond pulse
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);

    // Turn off the trigger signal
    digitalWrite(trigPin, LOW);

    // Measure how long the echo pin stays HIGH
    // 25000 microseconds timeout prevents program freezing
    unsigned long duration = pulseIn(echoPin, HIGH, 25000);

    // Make sure a signal was received
    if (duration > 0)
    {
      // Convert the duration into distance in inches
      float inch = duration / 74.0 / 2.0;

      // Ignore unrealistic readings
      if (inch > 0.5 && inch < 30)
      {
        // Store the valid reading in the array
        readings[count] = inch;

        // Increase the valid reading counter
        count++;
      }
    }

    // Small delay between readings for stability
    delay(10);
  }

  // If no valid readings were found, return 0
  if (count == 0)
  {
    return 0;
  }

  // Add all valid readings together
  float sum = 0;

  for (int i = 0; i < count; i++)
  {
    sum += readings[i];
  }

  // Return the average distance
  return sum / count;
}





