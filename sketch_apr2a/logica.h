#ifndef LOGICA_H
#define LOGICA_H

enum Direcao {cima, baixo, direita, esquerda};

void atualizarOcupadoPosicoes();
void validarSticksTravados();
int stickNaPosicao(int);
int stickOcupando(int);
int proximoStickValidoHori(Direcao, int stickAtual);
int proximoStickvalidoVert(Direcao, int stickAtual);
bool validarApagarStick();
bool existeStickApagado();
bool podeRotacionar(int posicao);
int quantidadeApagado();


#endif // LOGICA_H
