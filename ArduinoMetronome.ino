#include <LiquidCrystal.h>
#include "pitches.h"
#include <EEPROM.h>

//Initializing LCD and button pins
LiquidCrystal lcd(8,9,10,11,12,13);
int AddPin = 7;
int SubtractPin = 6;
int StopPin = 5;
int buzzerPin = 4;

//Initialzizing LCD text values
int counter = 0;
int delaytime = 150;

//Initialzing variables for settingUp condition
bool settingUp = false;
int start;
unsigned int BPM = 60;

//Initiliazing variables for iterating speed
unsigned long pressStart = 0;
bool addPressed = false;
bool subPressed = false;

//initializing stop condition
bool stop = false;

//variable for delay after buttons are released
bool timerStarted = false;


//variable for tickMetronome method
unsigned long lastTick = 0; 

void tickMetronome(int BPM){
  
  unsigned long currentTick = millis();
  unsigned long delay = 60000/BPM;

  if(currentTick - lastTick >= delay){
    lastTick = currentTick;
    tone(buzzerPin, 3000, 30);
  }
}

void setup(){
  pinMode(AddPin, INPUT_PULLUP);
  pinMode(SubtractPin, INPUT_PULLUP);
  pinMode(StopPin, INPUT_PULLUP);

  //play bootup melody
  tone(buzzerPin, NOTE_B4, 150);
  delay(150);
  tone(buzzerPin, NOTE_D5, 150);
  delay(150);
  tone(buzzerPin, NOTE_F5,150);
  delay(1000);

  //EEPROM variables
int saved = EEPROM.read(0);

if(saved >= 20 && saved <= 300){
  BPM = saved;
}

  lcd.begin(16,2);  //begin(columns, rows)
  lcd.print("BPM: ");
  lcd.print(BPM);
  lcd.setCursor(0,1);
  lcd.print("metronome active");
}

void loop(){
  if(!stop){
  lcd.setCursor(0,0);
  lcd.print("BPM: ");
  lcd.print(BPM);
  lcd.print("   ");
  }

  if(digitalRead(AddPin) == LOW){

    settingUp = true;
    stop = false;
    lcd.setCursor(0,1);
    lcd.print("                ");
    lcd.setCursor(0,1);
    lcd.print("setting up BPM");

    if(!addPressed){
      addPressed = true;
      pressStart = millis();
    }
     unsigned long hold = millis() - pressStart;

    if(hold < 400){
      BPM++;
    } else if(hold < 1000){
      BPM += 2;
    } else {
      BPM += 4;
    }

    start = millis();
    EEPROM.write(0, BPM);
    tone(buzzerPin, NOTE_C5,75);
    delay(delaytime);
    
  } else {
    addPressed = false;
  }

  if(digitalRead(SubtractPin) == LOW && BPM != 0){
    settingUp = true;
    stop = false;
    lcd.setCursor(0,1);
    lcd.print("                ");
    lcd.setCursor(0,1);
    lcd.print("setting up BPM");
   

    if(!subPressed){
      subPressed = true;
      pressStart = millis();
    }
    unsigned long hold = millis() - pressStart;

    if(hold < 300){
      BPM--;
    } else if(hold < 1000){
      BPM -= 2;
    } else {
      BPM -= 4;
    }

    start = millis();
    EEPROM.write(0, BPM);
    tone(buzzerPin, NOTE_B4, 75);
    delay(delaytime);

  } else {
    subPressed = false;
  }
    

  if(digitalRead(StopPin) == LOW){
    stop = true;
    lcd.setCursor(0,0);
    lcd.print("      STOP      ");
    lcd.setCursor(0,1); 
    lcd.print("                ");
    lcd.setCursor(0,1); 
    lcd.print("press any key...");
  }

 bool anyButtonPressed = (digitalRead(AddPin) == LOW || digitalRead(SubtractPin) == LOW);

// When button is released, start the timeout timer
if (!anyButtonPressed && settingUp) {

    if (!timerStarted) {
        start = millis();      // start the 1250ms timer
        timerStarted = true;
    }

    if (millis() - start > 1250) {
        settingUp = false;     // exit setup mode
        timerStarted = false;  // reset timer
    }

} else {
    // Button is pressed → reset timer logic
    timerStarted = false;
}

  if(!settingUp && !stop){
    tickMetronome(BPM);
    lcd.setCursor(0,1);
    lcd.print("metronome active");
  }
}

