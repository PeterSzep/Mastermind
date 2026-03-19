#include <stdio.h>
#include <stdlib.h>
#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include "mastermind.h"
#include "lcd_wrapper.h"
#include <time.h>
#include <string.h>
#include <ctype.h>


void setup() {
  Serial.begin(9600);
  int seed = analogRead(A3);
  srand(seed);

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.print("Welcome to MasterMind!");

  pinMode(BTN_1_PIN, INPUT_PULLUP);
  pinMode(BTN_2_PIN, INPUT_PULLUP);
  pinMode(BTN_3_PIN, INPUT_PULLUP);
  pinMode(BTN_4_PIN, INPUT_PULLUP);
  pinMode(BTN_ENTER_PIN, INPUT_PULLUP);

  pinMode(LED_RED_1, OUTPUT);
  pinMode(LED_BLUE_1, OUTPUT);
  pinMode(LED_RED_2, OUTPUT);
  pinMode(LED_BLUE_2, OUTPUT);
  pinMode(LED_RED_3, OUTPUT);
  pinMode(LED_BLUE_3, OUTPUT);
  pinMode(LED_RED_4, OUTPUT);
  pinMode(LED_BLUE_4, OUTPUT);

  turn_off_leds();

  char* code = generate_code(false, 4);
  play_game(code);
  free(code);
}


void loop() {

}
