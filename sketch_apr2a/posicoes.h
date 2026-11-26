#include <stdint.h>

#ifndef POSICOES_H
#define POSICOES_H

struct Posicoes{
  short int pontosXEmPe[8];
  short int pontosYEmPe[8];

  short int pontosXDeitado[8];
  short int pontosYDeitado[8];

  bool soPodeDeitar;
  bool ocupado;
};

extern Posicoes posicoes[30];

void iniciarPosicoes();


#endif // POSICOES_H



