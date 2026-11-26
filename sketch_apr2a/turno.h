#include "player.h"
#include "sticks.h"

#ifndef TURNO_H
#define TURNO_H

void turno(struct Player *player);
void moverPalitoJogador(Player *jogador, Stick *palito);
void moverStickApagado(Player* player);
void SixSticks();
extern bool jogo;
extern short int ganhador;

#endif // TURNO_H
