/*
  Reads PWM signal from the output of an RC receiver channel
  Requires the MedianFilterLib2 library at https://github.com/warhog/Arduino-MedianFilter
*/
#include <ESP8266WiFi.h>
#include "MedianFilterLib2.h"

MedianFilter2<int> medianFilter2(5);

#define LED_LOAD 14
#define RCV_SIG 3 // GPIO3 (RX) should be an input, otherwise it's easy to short out when next re-programming without a 330R resistor
#define BLUE_LED 1 // GPIO1 (TX) always outputs a start up message on boot, so should keep this pin as an output 
                   // if not using a 330R resistor between GPIO1 and whatever output is driving this as an input

int channelValue; // Variable to store the pulse width
int ledBrightness;
int ledstate = 0;

void setup() {
  WiFi.mode(WIFI_OFF);
  pinMode(RCV_SIG, INPUT); // inputs receiver channel output
  pinMode(LED_LOAD, OUTPUT_OPEN_DRAIN); // outputs to NPN transistor to LED load
  pinMode(BLUE_LED, OUTPUT);
}

void loop() {
  // Read the pulse width from the channel pin using pulseIn()
  // This function measures how long the pin stays HIGH in microseconds
  // Normally if using half channel width of 0-100, this value will be from 1000 to 2000.

  // Do this 5 times, then use the median value
  for (int i=0; i<5; i++) {
    medianFilter2.AddValue(pulseIn(RCV_SIG, HIGH, 25000));
  }

  channelValue = medianFilter2.GetFiltered();
  ledBrightness = map(channelValue, 1000, 2000, 0, 255); // map values from 1000-2000 to 0-255 
  ledBrightness = (ledBrightness < 20) ? 0 : ledBrightness;

  // testing
  //ledBrightness = random(0, 255);

  analogWrite(LED_LOAD, ledBrightness);

  delay(200); // 1/5th second delay between readings, really don't need to waste power doing this constantly
              // since setting light brighness is not done often nor is it critcal for immediate response
              
  // flash blue led to show it's running
  digitalWrite(BLUE_LED, ledstate);
  ledstate = abs(ledstate - 1);              
}