#ifndef CARTAS_H
#define CARTAS_H

struct Cartas {
  short int numSticks;
  short int numCartaDisplay;
  short int posicoes[6];
  short int pontosX[12];
  short int pontosY[12];
  bool inGame;
};

extern Cartas cartas[10]; 

void iniciarCartas(int posicart, int numCarta);
int findMatchingCard(short int numeroJogador);
void ApagarCartaFeita(struct Player *player, short int numCartaFeita);


#endif // CARTAS_H