#include <Arduino.h>
#include "display.h"
#include "defines.h"
#include "turno.h"
#include "player.h"
#include "logica.h"
#include "pitches.h"
#include "rotacionar.h" 
#include "posicoes.h"
#include "mover.h"
#include "cartas.h"
  
bool jogo = true;
short int ganhador = 0;

// Redesenha os sticks em jogo e marca suas posições como ocupadas.
// Necessário a cada ciclo: o piscar() pode deixar apagado um stick que deixou de ser selecionado,
// e iniciarPosicoes() limpa a ocupação depois que os sticks são posicionados.
void sincronizarSticks(){
  for(int i = 0; i < 6; i++){
    if(sticks[i].inGame){
      displayStick(&sticks[i]);
      posicoes[sticks[i].posicao].ocupado = true;
    }
  }
}

void SixSticks(){
  jogo = true;
  while(jogo){
    displayCentral.setPoint(1, 1, true);
    turno(&player1);
    displayCentral.setPoint(1, 1, false);
    if(jogo == false) break;
    displayCentral.setPoint(2, 2, true);
    turno(&player2);
    displayCentral.setPoint(2, 2, false);
  }
}

void verificarCartasFeitas(struct Player *player) {
  short int cartaFeita = findMatchingCard(player->number);
  if(cartaFeita != -1){
      ApagarCartaFeita(player,cartaFeita);
  }
}

void turno(struct Player *player){
  int stick_selecionado = 0;
  int buzzerPin = BUZZER_PIN;
  int newValue = 0; 
  player->movimentos = 3;
  short int mov_anterior;
  player->turno = true;
  Direcao dir;
  validarSticksTravados();
  recursosPlayer(player->movimentos, player->number);
  while (player->turno) {
    sincronizarSticks();
    player->vertical = analogRead(player->analoVert);
    player->horizontal = analogRead(player->analogHor);
    int rotacionar = digitalRead(player->botaoRotacionar);
    int mover = digitalRead(player->mover);
    piscar(&sticks[stick_selecionado]);
    garantiStickLigado(&sticks[stick_selecionado]);
    garantirStickForaJogoLigado();
    mov_anterior = player->movimentos;

    if (player->vertical > 700) {
      player->number == 1 ? dir = cima : dir = baixo; 
      stick_selecionado = proximoStickValidoHori(dir, stick_selecionado);
      tocarSomSelecao(stick_selecionado, buzzerPin);
      delay(200);
    }
    else if (player->vertical < 300) {
      player->number == 1 ? dir = baixo : dir = cima; 
      stick_selecionado = proximoStickValidoHori(dir, stick_selecionado);
      tocarSomSelecao(stick_selecionado, buzzerPin);
      delay(200);
    }
    else if (player->horizontal > 700) {
      player->number == 1 ? dir = esquerda : dir = direita; 
      stick_selecionado = proximoStickvalidoVert(dir, stick_selecionado);
      tocarSomSelecao(stick_selecionado, buzzerPin);
      delay(200);
    }
    else if (player->horizontal < 300) {
      player->number == 1 ? dir = direita : dir = esquerda; 
      stick_selecionado = proximoStickvalidoVert(dir, stick_selecionado);
      tocarSomSelecao(stick_selecionado, buzzerPin);
      delay(200);
    }

    if (rotacionar == LOW) {
      if(podeRotacionar(sticks[stick_selecionado].posicao) && sticks[stick_selecionado].inGame){
        rotacionarStick(&sticks[stick_selecionado]);
        sonRotacao(buzzerPin);
        verificarCartasFeitas(player);
      } else {
        tocarSomErro(buzzerPin);
      }
    }
    if (mover == LOW) {
      if(sticks[stick_selecionado].inGame){
        entraMovimento(buzzerPin);
        moverPalitoJogador(player, &sticks[stick_selecionado]);
        saiMovimento(buzzerPin);
        verificarCartasFeitas(player);
      } else {
        tocarSomErro(buzzerPin);
      }
    }
    else if(digitalRead(player->select) == LOW){
      existeStickApagado() ? moverStickApagado(player) : tocarSomErro(buzzerPin);
      verificarCartasFeitas(player);
    }
    if(mov_anterior != player->movimentos) recursosPlayer(player->movimentos, player->number);
    if(player->movimentos == 0) player->turno = false;
    if(player->points == 3){
      jogo = false;
      ganhador = player->number;
      player->turno = false;
    }
  }
}

void moverPalitoJogador(Player *jogador, Stick *palito) {
  short int posicaoAtual = palito->posicao;
  bool movendo = true;
  posicoes[posicaoAtual].ocupado = false;

  copiarStick(palito);
  apagarStick(palito);
  displayStick(&temporario);

  while (movendo) {
    // Leitura do joystick
    int leituraVert = analogRead(jogador->analoVert);
    int leituraHor = analogRead(jogador->analogHor);
    int apagar = digitalRead(jogador->botaoRotacionar);
    int botaoMover = digitalRead(jogador->mover);

    piscar(&temporario);
    garantiStickLigado(&temporario);

    // Movimento para cima
    if ((leituraVert > 700 && jogador->number == 1) || (leituraVert < 300 && jogador->number == 2)) {
      if (posicaoAtual % 6 == 5 && validarPosicao(posicaoAtual - 5)) {
        posicaoAtual -= 5;
      } else if (validarPosicao(posicaoAtual + 1)){
        posicaoAtual++;
      }
      moverPontosTemp(posicaoAtual, posicoes[posicaoAtual].soPodeDeitar);
      delay(200);
    }

    // Movimento para baixo
    else if ((leituraVert < 300 && jogador->number == 1) || (leituraVert > 700 && jogador->number == 2)) {
      if (posicaoAtual % 6 == 0 && validarPosicao(posicaoAtual + 5)) {
        posicaoAtual += 5;
      } else if (validarPosicao(posicaoAtual - 1)){
        posicaoAtual--;
      }
      moverPontosTemp(posicaoAtual, posicoes[posicaoAtual].soPodeDeitar);
      delay(200);
    }

    // Movimento para a direita
    else if ((leituraHor < 300 && jogador->number == 1) || (leituraHor > 700 && jogador->number == 2) ) {
      if (posicaoAtual + 6 >= 30 && validarPosicao(posicaoAtual - 24)){
        posicaoAtual -= 24;
      } else if (validarPosicao(posicaoAtual + 6)){
        posicaoAtual += 6;
      }
      moverPontosTemp(posicaoAtual, posicoes[posicaoAtual].soPodeDeitar);
      delay(200);
    }

    // Movimento para a esquerda
    else if ((leituraHor > 700 && jogador->number == 1) || (leituraHor < 300 && jogador->number == 2)) {
      if (posicaoAtual < 6 && validarPosicao(posicaoAtual + 24)){
        posicaoAtual += 24;
      } else if (validarPosicao(posicaoAtual - 6)){
        posicaoAtual -= 6;
      }
      moverPontosTemp(posicaoAtual, posicoes[posicaoAtual].soPodeDeitar);
      delay(200);
    }
    
    else if(botaoMover  == LOW){
      apagarStick(&temporario);
      copiarTemporaio(palito);
      displayStick(palito);
      if(posicaoAtual != palito->posicao){
        posicoes[palito->posicao].ocupado = false;
        posicoes[posicaoAtual].ocupado = true;
        palito->posicao = posicaoAtual;
        jogador->movimentos--;
        validarSticksTravados();
        movendo = false;
      }
      else {
        validarSticksTravados();
        movendo = false;
      }
    }
    
    else if(apagar == LOW){
      if(validarApagarStick()){
        apagarStick(&temporario);
        palito->inGame = false;
        jogador->movimentos--;
        posicoes[posicaoAtual].ocupado = false;
        validarSticksTravados();
        movendo = false;
        mostrarSticksApagados(quantidadeApagado());
      } else {
        tocarSomErro(BUZZER_PIN);        
      }
    }
  }
}

void moverStickApagado(Player *jogador){
  sonEntrarApagado(BUZZER_PIN);
  short int stickApagado = 0;
  short int posiInicial = 0;
  bool movendo = true;
  for(int i = 0; i < 6; i++){
    if(!sticks[i].inGame){
       stickApagado = i;
       break;
    }
  } 
  for(int i = 0; i < 30; i++){
    if(!posicoes[i].ocupado){
      posiInicial = i;
      break;
    } 
  }
  setTemporario(posiInicial);
  displayStick(&temporario);

  while (movendo){
    int leituraVert = analogRead(jogador->analoVert);
    int leituraHor = analogRead(jogador->analogHor);
    piscar(&temporario);
    garantiStickLigado(&temporario);
    int desenhar = digitalRead(jogador->botaoRotacionar);
    int cancelar = digitalRead(jogador->mover);

    if ((leituraVert > 700 && jogador->number == 1) || (leituraVert < 300 && jogador->number == 2)) {
      if (posiInicial % 6 == 5 && validarPosicao(posiInicial - 5)) {
        posiInicial -= 5;
      } else if (validarPosicao(posiInicial + 1)){
        posiInicial++;
      }
      moverPontosTemp(posiInicial, posicoes[posiInicial].soPodeDeitar);
      delay(200);
    }
    // Movimento para baixo
    else if ((leituraVert < 300 && jogador->number == 1) || (leituraVert > 700 && jogador->number == 2)) {
      if (posiInicial % 6 == 0 && validarPosicao(posiInicial + 5)) {
        posiInicial += 5;
      } else if (validarPosicao(posiInicial - 1)){
        posiInicial--;
      }
      moverPontosTemp(posiInicial, posicoes[posiInicial].soPodeDeitar);
      delay(200);
    }
    // Movimento para a direita
    else if ((leituraHor < 300 && jogador->number == 1) || (leituraHor > 700 && jogador->number == 2)) {
      if (posiInicial + 6 >= 30 && validarPosicao(posiInicial - 24)){
        posiInicial -= 24;
      } else if (validarPosicao(posiInicial + 6)){
        posiInicial += 6;
      }
      moverPontosTemp(posiInicial, posicoes[posiInicial].soPodeDeitar);
      delay(200);
    }
    // Movimento para a esquerda
    else if ((leituraHor > 700 && jogador->number == 1) || (leituraHor < 300 && jogador->number == 2)) {
      if (posiInicial < 6 && validarPosicao(posiInicial + 24)){
        posiInicial += 24;
      } else if (validarPosicao(posiInicial - 6)){
        posiInicial -= 6;
      }
      moverPontosTemp(posiInicial, posicoes[posiInicial].soPodeDeitar);
      delay(200);
    }
    else if(desenhar == LOW){
      apagarStick(&temporario);
      copiarTemporaio(&sticks[stickApagado]);
      displayStick(&sticks[stickApagado]);
      sticks[stickApagado].posicao = posiInicial;
      sticks[stickApagado].inGame = true;
      posicoes[posiInicial].ocupado = true;
      jogador->movimentos--;
      validarSticksTravados();
      mostrarSticksApagados(quantidadeApagado());
      movendo = false;
    } 
    else if(cancelar == LOW){
      apagarStick(&temporario);
      movendo = false;
    }    
  }  
  sonSairApagado(BUZZER_PIN);
}
