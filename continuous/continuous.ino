// Include the library
#include "Servo.h"
#include <IRremote.hpp>

#define SPEAKER_PIN 2

//#define NOTE_G3  196
//#define NOTE_A3  220
//#define NOTE_B3  247
//#define NOTE_C4  262
//#define NOTE_D4  294
//#define NOTE_E4  329
#define NOTE_Gb  370
#define NOTE_F4  349
#define NOTE_Eb4 311
#define NOTE_Db4 277
#define NOTE_S   0

// notes in the melody:
int melody[] = {
 NOTE_Gb,NOTE_F4,NOTE_Eb4,NOTE_Db4,NOTE_Eb4,NOTE_Eb4,NOTE_S,NOTE_Eb4,NOTE_Eb4,NOTE_S
};
// note durations: 4 = quarter note, 8 = eighth note, etc.:
int noteDurations[] = {
  2, 2, 2, 2, 4, 4, 2, 4, 4, 2
};

// declare functions
void right();
void left();
void disappear();
void pick_and_place();
void dance_party();
void stop_servos();
void music();

#define IR_RECEIVE_PIN 12

//IRrecv irrecv(IR_RECEIVE_PIN);
//decode_results results;


// Create the servo object
Servo myservo9;
Servo myservo10;
Servo myservo3;
Servo myservo2;
// Setup section to run once


void setup() {

  Serial.begin(115200); // // Establish serial communication
  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK); // Start the receiver

  // Front continuous servo pin 9
  myservo9.attach(9); // attach the servo to our servo object
  myservo9.write(90); // stop the motor

  // Back continuous servo pin 10
  myservo10.attach(10); // attach the servo to our servo object
  myservo10.write(90); // stop the motor
  
  // Right arm positonal servo pin 3
  myservo3.attach(3, 500, 2500);
  myservo3.write(0);
  
  pinMode(2, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {

  if (IrReceiver.decode()) {
    int irCmd = IrReceiver.decodedIRData.command;
    switch (irCmd) {
      case 94:
        dance_party();
        break;
      case 71:
        stop_servos();
        break;
      case 67:
        right(1000);
        break;
      case 68:
        left(700);
        break;
      case 24:
        pick_and_place();
        break;
      case 8:
        music();
        break;
    }
    Serial.println(irCmd); // Print "old" raw data
    IrReceiver.printIRResultShort(&Serial); // Print complete received data in one line
    IrReceiver.printIRSendUsage(&Serial);   // Print the statement required to send this data
      //...
    stop_servos();
    IrReceiver.resume(); // Enable receiving of the next value
  }

}

void right(int delayMs) {
  myservo9.write(115); // rotate the motor clockwise
  myservo10.write(45); // rotate the motor clockwise
  delay(delayMs); // keep rotating 😀
}

void left(int delayMs){
  myservo9.write(65); // rotate the motor clockwise
  myservo10.write(120); // rotate the motor clockwise
  delay(delayMs); // keep rotating 😀
}

void slow_servo3(int deg, int delay_val) {
  int servo_deg = myservo3.read();
  if(servo_deg < deg) {
    for(int i = servo_deg; i == deg; ++i) {
      myservo3.write(i);
      delay(delay_val);
    }
  } else {
    for(int i = servo_deg; i == deg; --i) {
      myservo3.write(i);
      delay(delay_val);
    }
  }
}

void pick_and_place(){
  //"Line up the corner that says line up with the arrow"-JDS
  //joust pose
  myservo3.write(60);
  delay(1000);
  //JOUST!
  right(1300); //set 
  stop_servos();
  delay(1000);
  //pick up trash
  myservo3.write(30);
  delay (50);
  myservo3.write(0);
  delay(2000);
  //take to gyoti
  right(1000);
  stop_servos();
  delay(1000);
  //place
  myservo3.write(57);
  delay(1000);
  //back up leaving trash behind
  left(1050);
  stop_servos();
  delay(1000);
  myservo3.write(0);

  
}

void dance_party() {
  // spin cw
  myservo9.write(45); // rotate the motor clockwise
  myservo10.write(45); // rotate the motor clockwise

  delay(5000); // keep rotating 😀

  // spin ccw
  myservo9.write(135); // rotate the motor clockwise
  myservo10.write(135); // rotate the motor clockwise

  delay(5000); // keep rotating 😀
  // Loop to keep the motor turning!... harry potter........😀😀😀😀😀😀
  //😀😀😀😀😀😀😀😀😀😀😀😀😀😀😀😀....mechanimal111111111111...........
}

void music() {
  // iterate over the notes of the melody:
  int melody_iterations = 2;
  for (int i = 0; i < melody_iterations; i++) {
    for (int thisNote = 0; thisNote < 10; thisNote++) {
  
      // to calculate the note duration, take one second
      // divided by the note type.
      //e.g. quarter note = 1000 / 4, eighth note = 1000/8, etc.
      int noteDuration = 1650 / noteDurations[thisNote];
      tone(SPEAKER_PIN, melody[thisNote], noteDuration);
  
      // to distinguish the notes, set a minimum time between them.
      // the note's duration + 30% seems to work well:
      int pauseBetweenNotes = noteDuration / 1;
      delay(pauseBetweenNotes);
      // stop the tone playing:
      //noTone(SPEAKER_PIN);
    }
  }
}

void stop_servos() {
  myservo9.write(90); // rotate the motor clockwise
  myservo10.write(90); // rotate the motor clockwise
  //myservo3.write(0);//set arms to resting position
}
