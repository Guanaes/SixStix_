#ifndef PLAYER_H
#define PLAYER_H

struct Player{
  bool turno = false;
  short int vertical = 512;
  short int horizontal = 512;
  bool pressionadoR3 = false;
  short int movimentos = 0;
  short int botaoRotacionar;
  short int analogHor;
  short int analoVert;
  short int select;
  short int mover;
  short int number;
  short int points; 
};
extern Player player1;
extern Player player2;


#endif // PLAYER_H
