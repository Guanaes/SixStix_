#include "logica.h"
#include "display.h"
#include "sticks.h"
#include "ponto.h"
#include "posicoes.h"

void atualizarOcupadoPosicoes() {
  // Para cada posição possível
  for (int i = 0; i < 30; i++) {
    bool ocupado = false;
    // Verifica orientação em pé
    for (int j = 0; j < 8; j++) {
      // Converte para coordenadas do display central
      pontoreal = formatar_32x32_8x128(posicoes[i].pontosYEmPe[j], posicoes[i].pontosXEmPe[j]);
      if (displayCentral.getPoint(pontoreal.y, pontoreal.x)) {
        ocupado = true;
        break;
      }
    }
    // Se ainda não encontrado, verifica orientação deitada
    if (!ocupado && posicoes[i].soPodeDeitar) {
      for (int j = 0; j < 8; j++) {
        pontoreal = formatar_32x32_8x128(posicoes[i].pontosYDeitado[j], posicoes[i].pontosXDeitado[j]);
        if (displayCentral.getPoint(pontoreal.y, pontoreal.x)) {
          ocupado = true;
          break;
        }
      }
    }

    posicoes[i].ocupado = ocupado;
  }
}

// Conta quantas posições vizinhas (acima, abaixo, esquerda, direita) estão ocupadas
int vizinhosOcupados(int p) {
  int neighbors[4];
  int nCount = 0;
  // Acima
  if (p >= 6)     neighbors[nCount++] = p - 6;
  // Abaixo
  if (p < 24)     neighbors[nCount++] = p + 6;
  // Esquerda
  if ((p % 6) != 0) neighbors[nCount++] = p - 1;
  // Direita
  if ((p % 6) != 5) neighbors[nCount++] = p + 1;
  int countAdj = 0;
  for (int k = 0; k < nCount; k++) {
    if (posicoes[neighbors[k]].ocupado) countAdj++;
  }
  return countAdj;
}

void validarSticksTravados() {
  // Primeiro, atualiza posicoes[] para refletir ocupação atual
  atualizarOcupadoPosicoes();
  // Um stick fica travado quando tem dois ou mais vizinhos ocupados
  for (int i = 0; i < 6; i++) {
    sticks[i].travado = (vizinhosOcupados(sticks[i].posicao) >= 2);
  }
}


// Retorna o índice do stick em jogo nessa posição, ou -1 se não houver nenhum
int stickNaPosicao(int posicao) {
  for(int j = 0; j < 6; ++j){
    if(sticks[j].inGame && sticks[j].posicao == posicao){
      return j;
    }
  }
  return -1;
}

// Retorna o stick que ocupa a posição, ou -1 se a posição estiver livre
int stickOcupando(int posicao) {
  if(!posicoes[posicao].ocupado) return -1;
  return stickNaPosicao(posicao);
}

// Se não houver stick válido na direção, mantém o stick atual selecionado
int proximoStickValidoHori(Direcao direcao, int stickAtual){
  int posicaoAtual = sticks[stickAtual].posicao;
  int inicio = posicaoAtual - (posicaoAtual % 6);
  int fim = inicio + 5;
  int encontrado;
  if(direcao == cima){
    for(int i = posicaoAtual + 1; i <= fim; i++){
      if((encontrado = stickOcupando(i)) != -1)
        return encontrado;
    }
  } else if (direcao == baixo){
    for(int i = posicaoAtual - 1; i >= inicio; i--){
      if((encontrado = stickOcupando(i)) != -1)
        return encontrado;
    }
  }
  return stickAtual;
}

int proximoStickvalidoVert(Direcao direcao, int stickAtual){
  int posicaoAtual = sticks[stickAtual].posicao;
  int inicio = posicaoAtual % 6;
  int fim = inicio + 24;
  int encontrado;
  //Direita
  if(direcao == direita){
    for(int i = posicaoAtual + 6; i <= fim; i+=6){
      if((encontrado = stickOcupando(i)) != -1)
        return encontrado;
    }
    for(int i = inicio; i < posicaoAtual; i+=6){
      if((encontrado = stickOcupando(i)) != -1)
        return encontrado;
    }
  } else if (direcao == esquerda){ //Esquerda
    for(int i = posicaoAtual - 6; i >= inicio; i-=6){
      if((encontrado = stickOcupando(i)) != -1)
        return encontrado;
    }
    for(int i = fim; i > posicaoAtual; i-=6){
      if((encontrado = stickOcupando(i)) != -1)
        return encontrado;
    }
  }
  return stickAtual;
}

bool validarApagarStick(){
  short int count = 0;
  for(int i = 0; i < 6; i++)
    if(!sticks[i].inGame)
      count++;
  if(count == 2)
    return false;
  else 
    return true;
}

bool existeStickApagado(){
  for(int i = 0; i < 6; i++)
    if(!sticks[i].inGame) return true; 
  
  return false;
}

// Stick travado (dois ou mais vizinhos ocupados) não pode rotacionar
bool podeRotacionar(int posicao){
  return vizinhosOcupados(posicao) < 2;
}

int quantidadeApagado(){
  int count = 0;
  for(int i = 0; i < 6; i++)
    if(!sticks[i].inGame) count ++;
  
  return count;
}

