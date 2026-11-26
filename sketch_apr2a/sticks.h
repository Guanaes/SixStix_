#ifndef STICKS_H
#define STICKS_H

struct Stick{
  unsigned short int pontosX[8];
  unsigned short int pontosY[8];
  unsigned short int display = 0;
  unsigned short int posicao = 0;
  const unsigned short int alturaEmPe= 4;
  const unsigned short int larguraEmpe = 2;
  const unsigned short int alturaDeitado= 2;
  const unsigned short int larguraDeitado = 4;
  bool deitado = false;
  bool inGame = true;
  bool travado = false;
};

extern Stick sticks[6];
extern Stick temporario;

void rotacionarPontos(struct Stick *stick);
void iniciarSticks();

#endif // STICKS_H
