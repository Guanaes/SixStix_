#include "pitches.h"
#include <Arduino.h>


void tocarSomSelecao(int stick_selecionado, int buzzerPin) {
  // Um array de notas para cada posição do stick
  const int tones[] = {
    NOTE_C4, NOTE_D4, NOTE_E4, NOTE_F4, NOTE_G4, NOTE_A4
  };

  // Proteção para índice inválido
  if (stick_selecionado >= 0 && stick_selecionado < 6) {
    tone(buzzerPin, tones[stick_selecionado], 100);  // tone() com duração para sozinho, sem travar o jogo
  }
}

void tocarSomInicio(int buzzerPin) {
  tone(buzzerPin, NOTE_C4, 150);
  delay(150);
  tone(buzzerPin, NOTE_E4, 150);
  delay(150);
  tone(buzzerPin, NOTE_G4, 200);
  delay(200);
  noTone(buzzerPin);
}
void tocarSomErro(int buzzerPin) {
  // Play a distinct error sound: two short low beeps
  tone(buzzerPin, NOTE_E2, 150);  // First beep
  delay(200);                     // Short delay after the beep
  tone(buzzerPin, NOTE_E2, 150);  // Second beep
  delay(200);
  noTone(buzzerPin);              // Stop sound
}

// Short melody for entering movement
void entraMovimento(int buzzerPin) {
  tone(buzzerPin, NOTE_E4, 100);
  delay(150);
  tone(buzzerPin, NOTE_G4, 100);
  delay(150);
  tone(buzzerPin, NOTE_C5, 200);
  delay(250);
  noTone(buzzerPin);
}

void saiMovimento(int buzzerPin){
  tone(buzzerPin, NOTE_C5, 100);
  delay(150);
  tone(buzzerPin, NOTE_G4, 100);
  delay(150);
  tone(buzzerPin, NOTE_E4, 200);
  delay(250);
  noTone(buzzerPin);
}

void sonEntrarApagado(int buzzerPin) {
  tone(buzzerPin, NOTE_D4, 120);
  delay(170);
  tone(buzzerPin, NOTE_F4, 120);
  delay(170);
  tone(buzzerPin, NOTE_A4, 250);
  delay(300);
  noTone(buzzerPin);
}

void sonSairApagado(int buzzerPin) {
  tone(buzzerPin, NOTE_A4, 120);
  delay(170);
  tone(buzzerPin, NOTE_F4, 120);
  delay(170);
  tone(buzzerPin, NOTE_D4, 250);
  delay(300);
  noTone(buzzerPin);
}

void sonRotacao(int buzzerPin) {
  tone(buzzerPin, NOTE_G4, 80);
  delay(100);
  tone(buzzerPin, NOTE_B4, 80);
  delay(100);
  tone(buzzerPin, NOTE_D5, 80);
  delay(100);
  tone(buzzerPin, NOTE_B4, 80);
  delay(100);
  tone(buzzerPin, NOTE_G4, 150);
  delay(200);
  noTone(buzzerPin);
}

void tocarSomVitoria(int buzzerPin) {
  tone(buzzerPin, NOTE_C5, 120);
  delay(150);
  tone(buzzerPin, NOTE_E5, 120);
  delay(150);
  tone(buzzerPin, NOTE_G5, 120);
  delay(150);
  tone(buzzerPin, NOTE_C6, 300);
  delay(350);
  tone(buzzerPin, NOTE_G5, 120);
  delay(150);
  tone(buzzerPin, NOTE_C6, 500);
  delay(550);
  noTone(buzzerPin);
}




