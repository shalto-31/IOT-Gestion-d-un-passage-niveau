#include <ESP32Servo.h>

//init leds
int led_1 = 22;
unsigned long timer_red = 1000;
int led_2 = 23;

//init bouttons
int green_btn_pin = 19;
int green_old_btt_value = HIGH;
unsigned long green_btn_pressed_time = 0;

int red_btn_pin = 13;
int red_old_btt_value = HIGH;
unsigned long red_btn_pressed_time = 0;

//init servo
Servo essuie_glasse;
int servo_pin = 32;
int angle = 0;
unsigned long door_timer = 0;

//variables d'environnement
unsigned long cur_time = 0;
bool clignote = false;

void setup() {
  pinMode(led_1, OUTPUT); //le pin écoute output
  pinMode(led_2, OUTPUT);
  pinMode(red_btn_pin, INPUT_PULLUP); //le pin écoute intput_pullup
  pinMode(green_btn_pin, INPUT_PULLUP);
  essuie_glasse.attach(servo_pin); //servos écoute son pin
  essuie_glasse.write(angle); //initie le servo à l'angle 0
}

void door(){
  // delai de 3sec de la porte
  if (door_timer + 3000 < cur_time){
    essuie_glasse.write(90);
  }
}

void clignotement() {
  if (timer_red < cur_time) { //chaque 1000ms les leds changent d'état
    timer_red = cur_time + 1000;
    digitalWrite(led_1, !digitalRead(led_1));
    digitalWrite(led_2, !digitalRead(led_1));
  }
}

void btn_red(){
  int red_cur_value = digitalRead(red_btn_pin);
  //anti_rebon + delay de 80ms
  if (red_cur_value != red_old_btt_value && cur_time >= red_btn_pressed_time + 80) {
    //re-innitie les valeurs à l'état/temps actuel
    red_btn_pressed_time = cur_time;
    red_old_btt_value = red_cur_value;
    //si le btn est pressé
    if (red_cur_value == LOW) {
      clignote = true;
      door_timer = cur_time;
      Serial.println("Red pressed");
    }
  }
}

void btn_green(){
  int green_cur_value = digitalRead(green_btn_pin);
  if (green_cur_value != green_old_btt_value && cur_time >= green_btn_pressed_time + 80) {
    green_btn_pressed_time = cur_time;
    green_old_btt_value = green_cur_value;
    if (green_cur_value == LOW) {
      clignote = false;
      digitalWrite(led_1, LOW);
      digitalWrite(led_2, LOW);
      Serial.println("green pressed");
      essuie_glasse.write(0);
    }
  }
}

void loop() {
  cur_time = millis();
  //active la porte et le btn rouge plus le clignotement
  if (clignote){
    clignotement();
    door();
    if (door_timer + 3000 < cur_time){
      btn_green();
    }
  //active le btn rouge
  } else {
    btn_red();
  }
}
