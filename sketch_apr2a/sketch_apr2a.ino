#include <MD_MAX72xx.h>

#include "defines.h"
#include "pitches.h"
#include "posicoes.h"
#include "display.h"
#include "ponto.h"
#include "player.h"
#include "sticks.h"
#include "borda.h"
#include "mover.h"
#include "logica.h"
#include "rotacionar.h"
#include "turno.h"
#include "cartas.h"


void setup() {
  displayCentral.begin(); displayCentral.clear(); displayCentral.control(MD_MAX72XX::INTENSITY, 1);
  displayAux.begin();    displayAux.clear();   displayAux.control(MD_MAX72XX::INTENSITY, 1);

  // Configurações de entrada
  pinMode(VERT_PIN_P1, INPUT); pinMode(HORZ_PIN_P1, INPUT); pinMode(SEL_PIN_P1, INPUT_PULLUP);
  pinMode(VERT_PIN_P2, INPUT); pinMode(HORZ_PIN_P2, INPUT); pinMode(SEL_PIN_P2, INPUT_PULLUP);
  pinMode(BOTAO_ROTACIONAR_P1, INPUT_PULLUP); pinMode(BOTAO_MOVER_P1, INPUT_PULLUP);
  pinMode(BOTAO_ROTACIONAR_P2, INPUT_PULLUP); pinMode(BOTAO_MOVER_P2, INPUT_PULLUP);
  
  tocarSomInicio(BUZZER_PIN);
  initCards();
  borda();
  iniciarPosicoes();
  iniciarSticks();
  iniciarPlayer();
}

void loop() {
  SixSticks();
  unsigned long inicioVitoria = millis();
  mostrarGanhador(ganhador);
  tocarSomVitoria(BUZZER_PIN);
  while(millis() - inicioVitoria < 5000);  // Mostra o ganhador por 5 segundos
  reiniciar();
}

void iniciarPlayer(){
  player1.botaoRotacionar = BOTAO_ROTACIONAR_P1;
  player1.mover = BOTAO_MOVER_P1;
  player1.analogHor = HORZ_PIN_P1;
  player1.analoVert = VERT_PIN_P1;
  player1.select = SEL_PIN_P1;
  player1.turno = true;
  player1.number = 1;
  player1.points = 0; 

  player2.botaoRotacionar = BOTAO_ROTACIONAR_P2;
  player2.mover = BOTAO_MOVER_P2;
  player2.analogHor = HORZ_PIN_P2;
  player2.analoVert = VERT_PIN_P2;
  player2.select = SEL_PIN_P2;
  player2.turno = true;
  player2.number = 2;
  player2.points = 0;
}

void initCards(){
  const short int totalCards = 6;
  const short int maxRandomValue = 10;
  bool used[maxRandomValue] = {false};
  // Desativa todas as cartas antes de sortear, para não sobrar carta do jogo anterior
  for(int i = 0; i < maxRandomValue; i++) cartas[i].inGame = false;
  randomSeed(analogRead(A5));
  for(int count = 0; count < totalCards; count++){
    int randomNumber;
    do{
      randomNumber = random(maxRandomValue);
    }while(used[randomNumber]);
    used[randomNumber] = true;
    iniciarCartas(count, randomNumber);
  }
}

void reiniciar(){
  displayAux.clear();
  displayCentral.clear();
  tocarSomInicio(BUZZER_PIN);
  initCards();
  borda();
  iniciarSticks();
  iniciarPosicoes();
  iniciarPlayer();
}





