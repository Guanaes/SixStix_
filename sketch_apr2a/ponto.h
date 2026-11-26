
#ifndef PONTO_H
#define PONTO_H

struct Ponto{
  int x = 0;
  int y = 0;
};

extern Ponto pontoreal;


Ponto inverterXDisplay(Ponto invert_x);

Ponto formatar_32x32_8x128(short int coluna, short int linha);

#endif // PONTO_H
