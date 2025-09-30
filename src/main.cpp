#include <Arduino.h>
#include <FastLED.h>
#include <MicroOscSlip.h>

#define MA_BROCHE_ANGLE 32
MicroOscSlip<128> monOsc(&Serial);
CRGB pixelAtom;

void setup() {
  Serial.begin(115200);
  FastLED.addLeds<WS2812, 27, GRB>(&pixelAtom, 1); 
}

void loop() {
  int maLectureAngle = analogRead(MA_BROCHE_ANGLE);
  delay(20);
  
  if(maLectureAngle < 1395){
    pixelAtom = CRGB(255,0,0);
    FastLED.show();
  } else if(maLectureAngle < 2730) {
    pixelAtom = CRGB(0,255,0);
    FastLED.show();
  } else {
    pixelAtom = CRGB(0,0,255);
    FastLED.show();
  }
  monOsc.sendInt( "/light" , maLectureAngle);
}
