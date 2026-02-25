

// BUTTON > BUZZER
// POT > SERVO | DONE!
// ULTRA > MOTOR (3 - 336CM Range)
// SOUND > LED | IN PROGRESS
#include <Servo.h> 

  Servo myservo;
  const int buzz = 8; //3 for my board  8 for bill
  const int button = 4; //8 for my board 4 for bill
  const int pot = A0;
  const int trigger = 5;
  const int echo = 6;
  const int led = 13;
  const int led2 = 12;
  const int led3 = 11;
  int potinput;
  int rotation;
  const int sound = A1;
  int analogsound;
  const int ena = 3;
  const int in1 = 7;
  const int in2 = 2;
  long cm;

void setup(){
  
  myservo.attach(9);
  pinMode(buzz, OUTPUT);
  pinMode(button, INPUT);
  pinMode(trigger, OUTPUT);
  pinMode(echo, INPUT);
  pinMode(pot, INPUT);
  pinMode(sound, INPUT);
  pinMode(led, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(ena, OUTPUT);

  Serial.begin(9600);
  
}
void ledfunc(){
  digitalWrite(led, LOW);
  digitalWrite(led2, LOW);
  digitalWrite(led3, LOW);
  
  
  if (analogsound >= 10){
    digitalWrite(led, HIGH);
  }
  if (analogsound >= 25){
    digitalWrite(led2, HIGH);
  }
  if (analogsound >= 50){
    digitalWrite(led3, HIGH);
  }
}


void soundsensor(){
  
  analogsound = map(analogRead(sound), 0,1023, 0, 200);
  Serial.println(analogsound);
}


void potentiometer(){
  int potinput = analogRead(pot);
  rotation = map(potinput, 0, 1023, 0, 180);
}

void servo(){
  myservo.write(rotation);

}

void buzzer(){
  if (digitalRead(button) == HIGH){
    tone(buzz, 1000);
  } else {
  noTone(buzz); // random noise outputted became quiteter after setting the noise to a negative number
  }
}

void ultrasonic(){
  
  digitalWrite(trigger, LOW);
   delayMicroseconds(2);
  digitalWrite(trigger, HIGH);
   delayMicroseconds(5);
  digitalWrite(trigger, LOW); //turning off and on the ultrasonic sensor
  
  long duration = pulseIn(echo, HIGH); //(reading the echo pin)
  cm = mSecToCM(duration); 	

  	Serial.print(cm); //will remove serial print later, just here to debub
  	Serial.print(" CM");
    delay(150);
  }
	long mSecToCM(long microseconds){ //such a good easy name for a variable
   	 return microseconds/29/2;
  }
void motor(){
  int motordrive = map(cm, 3, 336, 0, 100);
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  analogWrite(ena, motordrive);
  Serial.println(motordrive);
}


void loop()
{
  potentiometer();
  servo();
  soundsensor();
  ledfunc();
  buzzer();
  motor();
  ultrasonic();
}
