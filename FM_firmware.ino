/*
 Digital FM Radio using TEA5767 & Arduino Nano
 @loopest - https://github.com/loopest/arduino-tea5767-fm-digital-receiver


  License / Copyright:
  Copyright (c) 2026 [loopest]. Licensed under the MIT License.
*/

//libraries
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <TEA5767N.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
TEA5767N Radio = TEA5767N();

//character symbols
byte SND1x5[] = { B00001, B00011, B00101, B01001, B01001, B01011, B11011, B11000 }; // Musical Note Symbol
byte SSP1x5[] = { B00001, B00011, B01111, B01111, B01111, B01111, B00011, B00001 }; // Speaker Symbol

// pins
#define ENCODER_CLK 2
#define ENCODER_DT 3
#define BUTTON_MUTE 5
#define BUTTON_PRESET 6

// Var
float frequency = 100.1; // initial frequency of the radio when turned on.
bool isMuted = false;
int presetIndex = 0;
float presets[] = {100.1, 92.7, 91.9, 93.5, 98.3, 90.8, 106.4, 91.1}; // preset stations (currently are the most a
int numPresets = 8;

// Encoder var
volatile int lastEncoderState;
volatile int currentEncoderState;

unsigned long lastDisplayUpdate = 0;
const unsigned long DISPLAY_UPDATE_INTERVAL = 50;
bool displayNeedsUpdate = true;

unsigned long lastMuteTime = 0;
unsigned long lastPresetTime = 0;
const unsigned long DEBOUNCE_DELAY = 50;


void setup() {
  pinMode(ENCODER_CLK, INPUT_PULLUP);
  pinMode(ENCODER_DT, INPUT_PULLUP);
  pinMode(BUTTON_MUTE, INPUT_PULLUP);
  pinMode(BUTTON_PRESET, INPUT_PULLUP);

  lcd.init();
  lcd.backlight();
  
  //intro animation
  lcd.createChar(0, SND1x5);
  lcd.setCursor(3, 0);
  lcd.write(0);
  lcd.setCursor(5, 0);
  lcd.print("FM Radio");
  lcd.setCursor(0, 1);
  lcd.print("By loopest");
  delay(2000);
  lcd.clear();
 
  lastEncoderState = digitalRead(ENCODER_CLK);
  setFrequency(frequency);
  updateDisplay();
}


void loop() {
  unsigned long currentTime = millis();
  

  currentEncoderState = digitalRead(ENCODER_CLK);
  if (currentEncoderState != lastEncoderState) {
    
    if (digitalRead(ENCODER_DT) != currentEncoderState) {
      frequency += 0.1; // clockwise
    } else {
      frequency -= 0.1; // counter-clockwise
    }
   
    frequency = constrain(frequency, 87.5, 108.0);
    setFrequency(frequency);
    displayNeedsUpdate = true;
    lastEncoderState = currentEncoderState;
  }


  if (digitalRead(BUTTON_MUTE) == LOW && (currentTime - lastMuteTime) > DEBOUNCE_DELAY) {
    lastMuteTime = currentTime;
    isMuted = !isMuted;
    setMute(isMuted);
    displayNeedsUpdate = true;

    while(digitalRead(BUTTON_MUTE) == LOW) { 
      delay(1); 
    }
  }


  if (digitalRead(BUTTON_PRESET) == LOW && (currentTime - lastPresetTime) > DEBOUNCE_DELAY) {
    lastPresetTime = currentTime;
    presetIndex = (presetIndex + 1) % numPresets;
    frequency = presets[presetIndex];
    setFrequency(frequency);
    displayNeedsUpdate = true;
   
    while(digitalRead(BUTTON_PRESET) == LOW) {
      delay(1);
    }
  }

  
  if (displayNeedsUpdate && (currentTime - lastDisplayUpdate) > DISPLAY_UPDATE_INTERVAL) {
    updateDisplay();
    displayNeedsUpdate = false;
    lastDisplayUpdate = currentTime;
  }
}

void updateDisplay() {
  lcd.clear();
  

  lcd.setCursor(3, 0);
  lcd.print("Frequency:");
  

  bool onPreset = false;
  for (int i = 0; i < numPresets; i++) {
    if (abs(frequency - presets[i]) < 0.05) {
      onPreset = true;
      presetIndex = i;
      break;
    }
  }
  lcd.setCursor(0, 1);
  
  if (isMuted) {
  lcd.createChar(0, SSP1x5);
  lcd.setCursor(4, 1);
  lcd.write(0);
    lcd.setCursor(6,1);
    lcd.print("MUTED");
  } else {

    lcd.print(frequency, 2);
    lcd.print(" MHz");
   
    if (onPreset) {
      lcd.setCursor(12, 1);
      lcd.print("PS:");
      lcd.print(presetIndex + 1);
    }
  }
}
void setFrequency(float freq) {
  Radio.selectFrequency(freq);
}
void setMute(bool mute) {
  if (mute) {
    Radio.mute();
  } else {
    Radio.turnTheSoundBackOn();
  }
}
//by loopest
