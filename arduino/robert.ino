#include <LiquidCrystal.h>

const int BUTTON = 7;
const int PR = A5;
const int PIEZO = 2;
const int GAME = 3;

const int RS = 8;
const int E = 9;
const int DB4 = 10;
const int DB5 = 11;
const int DB6 = 12;
const int DB7 = 13;

int prValue;
int buttonState;
int gameState;
int buttonCount = 0;

// --- DIBUJO DE LA BARRA INVERTIDA ---
byte barraInvertida[8] = {
  B00000,
  B10000,
  B01000,
  B00100,
  B00010,
  B00001,
  B00000,
  B00000
};

int laughNotes[] = { 440, 523, 587, 659, 587, 523 };
int laughDurations[] = { 100, 100, 100, 100, 100, 200 };
int laughLength = 6;

int annoyedNotes[] = { 600, 520, 450, 400 };
int annoyedDurations[] = { 180, 200, 230, 320 };
int annoyedLength = 4;

int sleepNotes[] = { 523, 494, 440, 392, 330 };
int sleepDurations[] = { 200, 220, 250, 300, 500 };
int sleepLength = 5;

int singNotes[] = { 659, 784, 523, 587 };
int singDurations[] = { 150, 150, 150, 300 };
int singLength = 4;

int sleepSingNotes[] = {
  440, 494, 523, 494,
  440, 392, 440, 392
};
int sleepSingDurations[] = {
  180, 180, 220, 180,
  180, 200, 180, 220
};
int sleepSingLength = 8;

int awakeNotes[] = { 523, 659, 784, 988, 784, 659 };
int awakeDurations[] = { 120, 120, 150, 170, 150, 200 };
int awakeLength = 6;

int startGameNotes[] = { 659, 784, 988, 1319 };
int startGameDurations[] = { 120, 120, 150, 200 };
int startGameLength = 4;

int obsPos;        
bool jumping;
unsigned long jumpTimer = 0;
unsigned long jumpDuration = 500;
int score;

LiquidCrystal lcd(RS, E, DB4, DB5, DB6, DB7);

void setup()
{
  Serial.begin(9600);
  pinMode(BUTTON, INPUT);
  pinMode(GAME, INPUT);
  pinMode(PR, INPUT);
  pinMode(PIEZO, OUTPUT);
  lcd.begin(16, 2);
  
  // Guardamos la barra invertida en la memoria de la LCD
  lcd.createChar(0, barraInvertida); 
}

void loop()
{
  checkNotifications(); // Revisar si hay notificaciones al iniciar el loop
  prValue = analogRead(PR);
  if(prValue < 450){
    while(prValue < 450){
      checkNotifications(); // Revisar mientras duerme
      sleep();
    }
  }
  else{
    playMelody(awakeNotes, awakeDurations, awakeLength);
    lcd.setCursor(6,0);
    lcd.print("- -");
    lcd.setCursor(7, 1);
    lcd.print("O    ");
    delay(1000);
    lcd.setCursor(6,0);
    lcd.print("^ ^          ");
    lcd.setCursor(7, 1);
    lcd.print("-");
    delay(1000);
    lcd.setCursor(6,0);
    lcd.print("^ ^");
    lcd.setCursor(6, 1);
    lcd.write(byte(0)); // Imprime "\"
    lcd.print("_/");     // Imprime "_/"
    delay(1000);
    lcd.setCursor(6,0);
    lcd.print("^ ^");
    lcd.setCursor(6, 1);
    lcd.write(byte(0));
    lcd.print("_/");
    
    while (prValue > 450){
        checkNotifications(); // Revisar mientras está despierto
        awake();
    }
    
    playMelody(sleepNotes, sleepDurations, sleepLength);
    lcd.setCursor(6,0);
    lcd.print("- -");
    lcd.setCursor(6, 1);
    lcd.write(byte(0));
    lcd.print("_/   ");
    delay(1000);
    lcd.setCursor(6,0);
    lcd.print("- -          ");
    lcd.setCursor(6, 1);
    lcd.print(" O   ");
    delay(1000);
    lcd.setCursor(6,0);
    lcd.print("- -");
    lcd.setCursor(6, 1);
    lcd.print(" o ");
    delay(1000);
  }
}

void awake() {
  buttonState = digitalRead(BUTTON);
        while (buttonState == 1){
          lcd.setCursor(6, 0);
          lcd.print("> < JAJA!");
          lcd.setCursor(6, 1);
          lcd.write(byte(0));
          lcd.print("_/");
          playMelody(laughNotes, laughDurations, laughLength);
          lcd.setCursor(6,0);
        lcd.print("^ ^      ");
        lcd.setCursor(6, 1);
        lcd.write(byte(0));
        lcd.print("_/");
          buttonState = digitalRead(BUTTON);
          buttonCount++;
          if(buttonCount > 3){
            while(buttonState == 1){
            lcd.setCursor(6, 0);
            lcd.print("> < PARA!  ");
            lcd.setCursor(6, 1);
            lcd.print(" ^ ");
            playMelody(annoyedNotes, annoyedDurations, annoyedLength);
            delay(1000);
            buttonState = digitalRead(BUTTON);
            }
            lcd.setCursor(6,0);
            lcd.print("^ ^      ");
            lcd.setCursor(6, 1);
            lcd.write(byte(0));
            lcd.print("_/");
          }
        }
      gameState = digitalRead(GAME);
        if (gameState == 1){
          runGame();
        }
        buttonCount = 0;
        unsigned int chance = random(1, 65535); 
        if (chance == 10){
          lcd.setCursor(6, 1);
          lcd.print("LA LA");
          playMelody(singNotes, singDurations, singLength);
          lcd.setCursor(6,0);
        lcd.print("^ ^");
        lcd.setCursor(6, 1);
        lcd.write(byte(0));
        lcd.print("_/     ");
          chance = 1;
      }
        prValue = analogRead(PR);
    }
    
void sleep() {
    lcd.setCursor(6,0);
    lcd.print("- -");
    lcd.setCursor(0, 1);
    lcd.print("              ");
    lcd.setCursor(7, 1);
    lcd.print("-    ");
    delay(1000);
    lcd.setCursor(6,0);
    lcd.print("- -");
    lcd.setCursor(7, 1);
    lcd.print("o zZ");
    lcd.setCursor(6,0);
    lcd.print("- -");
      unsigned int chance = random(1, 65535); 
      if (chance == 10){
        playMelody(sleepSingNotes, sleepSingDurations, sleepSingLength);
      }
      delay(1000);
      prValue = analogRead(PR);
}

void playMelody(int notes[], int durations[], int length) {
  for (int i = 0; i < length; i++) {
    tone(PIEZO, notes[i], durations[i]);
    delay(durations[i] + 20);
  }
  noTone(PIEZO);
}

void runGame() {
  lcd.clear();
  obsPos = 15;
  jumping = false;
  score = 0;
  delay(500);
  playMelody(startGameNotes, startGameDurations, startGameLength);
  
  while (true) {
    checkNotifications(); // Revisar notificaciones incluso durante el juego
    lcd.clear();
    if (digitalRead(GAME) == HIGH && !jumping) {
      jumping = true;
      jumpTimer = millis();
    }

    if (jumping && millis() - jumpTimer > jumpDuration) {
      jumping = false;
    }

    if (jumping) {
      lcd.setCursor(2, 0); 
      lcd.print("O");
    } else {
      lcd.setCursor(2, 1);
      lcd.print("O");
    }

    if (obsPos >= 0) {
      lcd.setCursor(obsPos, 1);
      lcd.print("/");       // Imprime la barra normal
      lcd.write(byte(0));   // Imprime tu barra invertida para completar el triángulo
    }

    if (!jumping && obsPos == 2) {
      lcd.clear();
      lcd.setCursor(4, 0);
      lcd.print("GAME OVER");
      lcd.setCursor(4, 1);
      lcd.print("Score: ");
      lcd.print(score);
      playMelody(sleepNotes, sleepDurations, sleepLength);
      delay(2500);
      lcd.clear();
      lcd.setCursor(6,0);
      lcd.print("^ ^      ");
      lcd.setCursor(6, 1);
      lcd.write(byte(0));
      lcd.print("_/");
      return;
    }
    
    obsPos--;
    
    if (obsPos < -1) {
      obsPos = 15;
      score++;
    }

    delay(120);
  }
}

// --- NUEVA FUNCIÓN DE NOTIFICACIONES ---
void checkNotifications() {
  if (Serial.available() > 0) {
    String notification = Serial.readStringUntil('\n'); 
    
    // Reproduce sonido de alerta rápida
    tone(PIEZO, 1047, 100); 
    delay(100);
    tone(PIEZO, 1319, 150); 
    noTone(PIEZO);
    
    // Muestra en pantalla
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("! NUEVA NOTI !");
    lcd.setCursor(0, 1);
    lcd.print(notification.substring(0, 16)); 
    
    delay(3000); // Pausa de 3 segundos para que puedas leerlo
    lcd.clear(); 
  }
}