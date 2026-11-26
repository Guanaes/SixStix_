#include <MD_MAX72xx.h>
#include "defines.h"
#include "ponto.h"
#include "sticks.h"

#ifndef DISPLAY_H
#define DISPLAY_H

// Varieveis globais - Display Central
extern MD_MAX72XX displayCentral;
const short int TOTAL_PIX_CENTRAL_X = MAX_DEVICES_CENTRAL_DISPLAY * 8; //128 para 16 mod

// Varieveis globais - Display Auxiliar
extern MD_MAX72XX displayAux;
const short int TOTAL_PIX_AUX_X = MAX_DEVICES_AUX_DISPLAY * 8; //128 para 16 mod

extern unsigned long lastBlinkTime;
extern bool blinkState;


void displayPontoReal(short int coluna, short int linha);
void displayPontoRealDS(short int coluna, short int linha);
void apagarPontoRealDS(short int coluna, short int linha);
void displayStick(struct Stick *stick);
void apagarStick(struct Stick *stick);
void copiarStick(struct Stick *stick);
void copiarTemporaio(struct Stick *stick);
void piscar(Stick* exemplo);
void displayStickInicial(struct Stick* exemplo);
void garantiStickLigado(Stick* exemplo);
void garantirStickForaJogoLigado();
void setTemporario(int posicao);
void recursosPlayer(int movimentos, int player);
void mostrarSticksApagados(int quantidade);
void mostrarGanhador(short int ganhador);

#endif // DISPLAY_H