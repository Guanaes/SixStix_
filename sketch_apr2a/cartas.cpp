#include "cartas.h"
#include "display.h"
#include "player.h"
 

// posicoes: índice de cada stick da forma (L * 6 + C), negativo = deitado (horizontal).
// Só a forma importa: a carta é reconhecida em qualquer posição e rotação no tabuleiro.
Cartas cartas[10] = {
  {
    4,                // numSticks
    0,                // numCartaDisplay
    {15, 14, 13, -21, 0, 0},          // posicoes
    {4, 4, 4, 4, 4, 4, 6, 7, -1, -1, -1, -1}, // pontosX
    {4, 5, 7, 8, 10, 11, 10, 10, -1, -1, -1, -1},
    false 
  },
  {
    5,
    0,
    {-15, 21, 20, 9, 8, 0},
    {1, 1, 1, 1, 3, 4, 6, 6, 6, 6, -1, -1},
    {5, 6, 8, 9, 8, 8, 9, 8, 6, 5, -1, -1},
    false
  },
  {
    4,
    0,
    {15, 14, 13, -9, 0, 0},
    {4, 4, 4, 4, 4, 4, 1, 2, -1, -1, -1, -1},
    {4, 5, 7, 8, 10, 11, 10, 10, -1, -1, -1, -1},
    false
  },
  {
    5,
    0,
    {-15, 21, 9, 14, 13, 0},
    {1, 1, 3, 4, 4, 4, 4, 4, 6, 6, -1, -1},
    {9, 10, 9, 9, 3, 4, 6, 7, 9, 10, -1, -1},
    false
  },
  {
    6,
    0,
    {15, 14, -21, -20, -9, -8},
    {1, 2, 4, 4, 6, 7, 1, 2, 4, 4, 6, 7},
    {6, 6, 6, 7, 6, 6, 10, 10, 10, 9, 10, 10},
    false
  },
  {
    6,
    0,
    {15, 14, 13, -21, -20, -19},
    {4, 4, 4, 4, 4, 4, 6, 7, 6, 7, 6, 7},
    {4, 5, 7, 8, 10, 11, 4, 4, 7, 7, 10, 10},
    false
  },
  {
    4,
    0,
    {15, 14, -9, -20, 0, 0},
    {1, 2, 4, 4, 4, 4, 6, 7, -1, -1, -1, -1},
    {9, 9, 9, 8, 6, 5, 5, 5, -1, -1, -1, -1},
    false
  },
  {
    6,
    0,
    {-15, -14, 21, 20, 9, 8},
    {1, 1, 3, 4, 6, 6, 1, 1, 3, 4, 6, 6},
    {7, 6, 6, 6, 7, 6, 9, 10, 9, 9, 9, 10},
    false
  },
  {
    5,
    0,
    {-15, -14, 9, 8, 21, 0},
    {1, 1, 3, 4, 1, 1, 3, 4, 6, 6, -1, -1},
    {7, 6, 6, 6, 9, 10, 9, 9, 10, 9, -1, -1},
    false
  },
  {
    4, 
    0, 
    {-15, 21, 9, 10, 0, 0},
    {2, 2, 2, 2, 4, 5, 7, 7, -1, -1, -1, -1},
    {9, 10, 7, 6, 6, 6, 6, 7, -1, -1, -1, -1},
    false
  }
};

void iniciarCartas(int posicart, int numCarta){
  cartas[numCarta].numCartaDisplay = posicart;
  cartas[numCarta].inGame = true;
  if(posicart < 3){
    for(int i = 0; i < 12; i++){
      int tempX = cartas[numCarta].pontosX[i] + ( 8 * posicart );
      if(tempX > 0 && cartas[numCarta].pontosY[i] > 0){
        displayPontoRealDS(cartas[numCarta].pontosY[i], tempX);
      } 
    }
  } else {
    for(int i = 0; i < 12; i++){
      int tempY = cartas[numCarta].pontosY[i] + 16;
      int tempX = cartas[numCarta].pontosX[i] + ( 8 * (posicart % 3));
      if(tempX > 0 && tempY > 0){
        displayPontoRealDS(tempY, tempX);
      }
    }
  }
}

// Um stick de uma forma: C = posicao % 6 (0 embaixo ... 5 em cima),
// L = posicao / 6 (0 à esquerda ... 4 à direita), deitado = horizontal
struct StickForma {
  short int C;
  short int L;
  bool deitado;
};

// Desloca a forma para que o menor C e o menor L fiquem em 0,
// assim a posição da forma no tabuleiro deixa de importar
static void normalizarForma(StickForma forma[], short int n) {
  short int menorC = forma[0].C, menorL = forma[0].L;
  for (short int i = 1; i < n; i++) {
    if (forma[i].C < menorC) menorC = forma[i].C;
    if (forma[i].L < menorL) menorL = forma[i].L;
  }
  for (short int i = 0; i < n; i++) {
    forma[i].C -= menorC;
    forma[i].L -= menorL;
  }
}

// Gira a forma um quarto de volta: (C, L) -> (-L, C), e troca deitado/em pé.
// Funciona porque as posições têm o mesmo espaçamento nos dois eixos
// e cada stick fica centrado na sua posição.
static void girarForma(StickForma forma[], short int n) {
  for (short int i = 0; i < n; i++) {
    short int C = forma[i].C;
    forma[i].C = -forma[i].L;
    forma[i].L = C;
    forma[i].deitado = !forma[i].deitado;
  }
}

// Compara duas formas com o mesmo número de sticks, sem depender da ordem
static bool formasIguais(const StickForma a[], const StickForma b[], short int n) {
  for (short int i = 0; i < n; i++) {
    bool encontrou = false;
    for (short int j = 0; j < n; j++) {
      if (a[i].C == b[j].C && a[i].L == b[j].L && a[i].deitado == b[j].deitado) {
        encontrou = true;
        break;
      }
    }
    if (!encontrou) return false;
  }
  return true;
}

// Verifica se a forma do tabuleiro (já normalizada) é a forma da carta em alguma das 4 rotações
static bool cartaCorresponde(short int numCarta, const StickForma tabuleiro[], short int n) {
  if (cartas[numCarta].numSticks != n) return false;

  StickForma forma[6];
  for (short int i = 0; i < n; i++) {
    short int raw = cartas[numCarta].posicoes[i];
    forma[i].C = abs(raw) % 6;
    forma[i].L = abs(raw) / 6;
    forma[i].deitado = (raw < 0);
  }

  for (short int rotacao = 0; rotacao < 4; rotacao++) {
    normalizarForma(forma, n);
    if (formasIguais(forma, tabuleiro, n)) return true;
    girarForma(forma, n);
  }
  return false;
}

// Retorna a carta do jogador formada pelos sticks em jogo, em qualquer posição
// e rotação do tabuleiro, ou -1 se nenhuma carta foi formada
int findMatchingCard(short int numeroJogador) {
  StickForma tabuleiro[6];
  short int n = 0;
  for (short int i = 0; i < 6; i++) {
    if (!sticks[i].inGame) continue;
    tabuleiro[n].C = sticks[i].posicao % 6;
    tabuleiro[n].L = sticks[i].posicao / 6;
    tabuleiro[n].deitado = sticks[i].deitado;
    n++;
  }
  if (n == 0) return -1;
  normalizarForma(tabuleiro, n);

  for (short int x = 0; x < 10; ++x) {
    if (!cartas[x].inGame) continue;
    // Cartas nos espaços 0-2 do display são do jogador 1, nos espaços 3-5 do jogador 2
    bool cartaDoJogador = (numeroJogador == 1) ? (cartas[x].numCartaDisplay < 3)
                                               : (cartas[x].numCartaDisplay >= 3);
    if (!cartaDoJogador) continue;
    if (cartaCorresponde(x, tabuleiro, n)) return x;
  }
  return -1;
}

void ApagarCartaFeita(struct Player *player, short int numCartaFeita){
  if(cartas[numCartaFeita].numCartaDisplay < 3 && player->number == 1){
    for(int i = 0; i < 12; i++){
      int tempX = cartas[numCartaFeita].pontosX[i] + (8 * cartas[numCartaFeita].numCartaDisplay);
      if(tempX > 0 && cartas[numCartaFeita].pontosY[i] > 0){
        apagarPontoRealDS(cartas[numCartaFeita].pontosY[i], tempX);
      } 
    } 
  }else if(cartas[numCartaFeita].numCartaDisplay >= 3 && player->number == 2){
    for(int i = 0; i < 12; i++){
      int tempY = cartas[numCartaFeita].pontosY[i] + 16;
      int tempX = cartas[numCartaFeita].pontosX[i] + ( 8 * (cartas[numCartaFeita].numCartaDisplay % 3));
      if(tempX > 0 && tempY > 0){
        apagarPontoRealDS(tempY, tempX);
      }
    }
  }
  player->points++;
  cartas[numCartaFeita].inGame = false;
}
