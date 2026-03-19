#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include "mastermind.h"
#include "lcd_wrapper.h"
#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

void render_current_guess(int current_guess[], int length);
bool compare_guess_with_secret(int guess[], char* secret, int length);
void winning_celebration();


char* generate_code(bool repeat, int length) {
    if (length < 1) {
        return NULL;
    }

    if (!repeat && length > 10) {
        return NULL; 
    }

    char* code = malloc((length + 1) * sizeof(char));
    
    const char digits[] = "0123456789";
    char available_digits[11];
    strcpy(available_digits, digits);

    for (int i = 0; i < length; ++i) {
        int index;
        if (repeat) {
            index = rand() % 10;
            code[i] = digits[index];
        } else {
            int remaining = 10 - i;
            index = rand() % remaining;
            code[i] = available_digits[index];
            for (int j = index; j < remaining - 1; ++j) {
                available_digits[j] = available_digits[j + 1];
            }
        }
    }

    code[length] = '\0';
    return code;
}

void render_current_guess(int current_guess[], int length) {
    lcd.clear();
    lcd.print("Guess: ");
    for (int i = 0; i < length; i++) {
        lcd.print(current_guess[i]);
    }
}

void get_score(char* secret, char* guess, int* peg_a, int* peg_b) {
    int length = strlen(secret);
    bool secret_used[length];
    bool guess_used[length];

    Serial.print("Secret: ");
    Serial.println(secret);
    Serial.print("Guess: ");
    Serial.println(guess);

    for (int i = 0; i < length; i++) {
        secret_used[i] = false;
        guess_used[i] = false;
    }

    *peg_a = 0;
    *peg_b = 0;

    for (int i = 0; i < length; i++) {
        if (secret[i] == guess[i]) {
            (*peg_a)++;
            secret_used[i] = true;
            guess_used[i] = true;

            Serial.print("Peg A match at index ");
            Serial.print(i);
            Serial.print(": ");
            Serial.println(secret[i]);
        }
    }

    for (int i = 0; i < length; i++) {
        if (guess_used[i]){
            continue;
        }

        for (int j = 0; j < length; j++) {
            if (secret_used[j]){
                continue;
            }

            if (guess[i] == secret[j]) {
                (*peg_b)++;
                secret_used[j] = true;
                break;
            }
        }
    }
}


void turn_off_leds() {
    digitalWrite(LED_RED_1, LOW);
    digitalWrite(LED_BLUE_1, LOW);
    digitalWrite(LED_RED_2, LOW);
    digitalWrite(LED_BLUE_2, LOW);
    digitalWrite(LED_RED_3, LOW);
    digitalWrite(LED_BLUE_3, LOW);
    digitalWrite(LED_RED_4, LOW);
    digitalWrite(LED_BLUE_4, LOW);
}

void render_leds(const int peg_a, const int peg_b) {
    const int red_leds[4]  = {LED_RED_1, LED_RED_2, LED_RED_3, LED_RED_4};
    const int blue_leds[4] = {LED_BLUE_1, LED_BLUE_2, LED_BLUE_3, LED_BLUE_4};

    int led_index = 0;

    for (int i = 0; i < peg_a && led_index < 4; i++, led_index++) {
        digitalWrite(red_leds[led_index], HIGH);
    }

    for (int i = 0; i < peg_b && led_index < 4; i++, led_index++) {
        digitalWrite(blue_leds[led_index], HIGH);
    }
}


void render_history(char *secret, char **history, const int entry){
    if (secret == NULL || history == NULL){
      return;
    }

    if (entry < 0){
      return;
    }

    char *guess = history[entry];
    if (guess == NULL) {
      return;
    }                         

    int peg_a = 0, peg_b = 0;
    get_score(secret, guess, &peg_a, &peg_b);          

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Try ");
    lcd.print(entry + 1);
    lcd.print(": ");
    lcd.print(guess);
}

bool compare_guess_with_secret(int guess[], char* secret, int length) {
    for (int i = 0; i < length; i++) {
        if (guess[i] != (secret[i] - '0')) {
  
            return false;
        }
    }
    return true; 
}

void play_game(char* secret) {
   
    const int CODE_LENGTH = 4;
    const int MAX_ATTEMPTS = 10;

    int current_guess[CODE_LENGTH] = {0, 0, 0, 0};
    int attempts = 0;
    bool game_won = false;

    lcd.clear();
    lcd.print("Start guessing");
    delay(1000);
    render_current_guess(current_guess, CODE_LENGTH);

    while (!game_won && attempts < MAX_ATTEMPTS) {
        bool confirmed = false;
        
        while (!confirmed) {
            turn_off_leds();

            if (digitalRead(BTN_1_PIN) == LOW) {
                current_guess[0] = (current_guess[0] + 1) % 10;
                render_current_guess(current_guess, CODE_LENGTH);
                while (digitalRead(BTN_1_PIN) == LOW);
                delay(150);
            }

            if (digitalRead(BTN_2_PIN) == LOW) {
                current_guess[1] = (current_guess[1] + 1) % 10;
                render_current_guess(current_guess, CODE_LENGTH);
                while (digitalRead(BTN_2_PIN) == LOW);
                delay(150);
            }

            if (digitalRead(BTN_3_PIN) == LOW) {
                current_guess[2] = (current_guess[2] + 1) % 10;
                render_current_guess(current_guess, CODE_LENGTH);
                while (digitalRead(BTN_3_PIN) == LOW);
                delay(150);
            }

            if (digitalRead(BTN_4_PIN) == LOW) {
                current_guess[3] = (current_guess[3] + 1) % 10;
                render_current_guess(current_guess, CODE_LENGTH);
                while (digitalRead(BTN_4_PIN) == LOW);
                delay(150);
            }

            if (digitalRead(BTN_ENTER_PIN) == LOW) {
                while (digitalRead(BTN_ENTER_PIN) == LOW);
                delay(150);
                confirmed = true;
            }
            
        }

        char guess_str[CODE_LENGTH + 1];
        for (int i = 0; i < CODE_LENGTH; i++) {
            guess_str[i] = '0' + current_guess[i];
        }
        guess_str[CODE_LENGTH] = '\0';

        int peg_a = 0, peg_b = 0;
        get_score(secret, guess_str, &peg_a, &peg_b);

        render_leds(peg_a, peg_b);

        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("Guess: ");
        lcd.print(guess_str);

        if (compare_guess_with_secret(current_guess, secret, 4) == true) {
            lcd.clear();
            lcd.print("You won! Code:");
            lcd.setCursor(0, 1);
            lcd.print(secret);
            game_won = true;
            winning_celebration();
            break;
        } else {
            for (int i = 0; i < CODE_LENGTH; i++) {
                current_guess[i] = 0;
            }
            attempts++;
            delay(1500);
            render_current_guess(current_guess, CODE_LENGTH);
        }
    }

    if (!game_won) {
        lcd.clear();
        lcd.print("Game Over!");
        lcd.setCursor(0, 1);
        lcd.print("Code: ");
        lcd.print(secret);
    }
}

void winning_celebration(){
    int red_leds[4]  = {LED_RED_1, LED_RED_2, LED_RED_3, LED_RED_4};
    int blue_leds[4] = {LED_BLUE_1, LED_BLUE_2, LED_BLUE_3, LED_BLUE_4};

    while(true){
        for(int i = 0; i < 4; i++){
            digitalWrite(red_leds[i], HIGH);
            digitalWrite(blue_leds[i], HIGH);
            delay(100);
            digitalWrite(red_leds[i], LOW);
            digitalWrite(blue_leds[i], LOW);
        }
    }
    
}


