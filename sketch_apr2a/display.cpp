#include "display.h"
#include "posicoes.h"


MD_MAX72XX displayCentral = MD_MAX72XX(HARDWARE_TYPE, DIN_PIN_CENTRAL_DISPLAY, CLK_PIN_CENTRAL_DISPLAY, CS_PIN_CENTRAL_DISPLAY, MAX_DEVICES_CENTRAL_DISPLAY);
MD_MAX72XX displayAux = MD_MAX72XX(HARDWARE_TYPE, DIN_PIN_AUX_DISPLAY, CLK_PIN_AUX_DISPLAY, CS_PIN_AUX_DISPLAY, MAX_DEVICES_AUX_DISPLAY);

unsigned long lastBlinkTime = 0;
bool blinkState = false;

// Só envia ao display os pontos que realmente mudam de estado. Cada setPoint()
// manda um pacote para a cadeia inteira de 16 módulos, então redesenhar pontos
// que já estavam acesos deixava o loop do jogo lento.
static void escreverPonto(MD_MAX72XX &display, short int coluna, short int linha, bool estado) {
  pontoreal = formatar_32x32_8x128(coluna, linha);
  if (display.getPoint(pontoreal.y, pontoreal.x) != estado)
    display.setPoint(pontoreal.y, pontoreal.x, estado);
}

void displayPontoReal(short int coluna, short int linha) {
  escreverPonto(displayCentral, coluna, linha, true);
}

void apagarPontoRealDS (short int coluna, short int linha){
  escreverPonto(displayAux, coluna, linha, false);
}

void displayPontoRealDS(short int coluna, short int linha){
  escreverPonto(displayAux, coluna, linha, true);
}

void displayStick(struct Stick *stick) {
  for (short int ponto = 0; ponto < 8; ponto++) 
    displayPontoReal(stick->pontosY[ponto], stick->pontosX[ponto]);
}

void apagarStick(struct Stick *stick) {
  for (short int ponto = 0; ponto < 8; ponto++)
    escreverPonto(displayCentral, stick->pontosY[ponto], stick->pontosX[ponto], false);
}

void copiarStick(struct Stick *stick) {
  for (short int ponto = 0; ponto < 8; ponto++) {
    temporario.pontosX[ponto] = stick->pontosX[ponto];
    temporario.pontosY[ponto] = stick->pontosY[ponto];
  }
  temporario.deitado = stick->deitado;
}

void copiarTemporaio(struct Stick *stick) {
  for (short int ponto = 0; ponto < 8; ponto++) {
    stick->pontosX[ponto] = temporario.pontosX[ponto];
    stick->pontosY[ponto] = temporario.pontosY[ponto];
  }
  stick->deitado = temporario.deitado;
}

void piscar(Stick* exemplo) {
  unsigned long currentMillis = millis();
  if (currentMillis - lastBlinkTime >= 250) {
    lastBlinkTime = currentMillis;
    blinkState = !blinkState;
    for (short int i = 0; i < 8; i++)
      escreverPonto(displayCentral, exemplo->pontosY[i], exemplo->pontosX[i], blinkState);
    garantiStickLigado(exemplo);
  }
}

void displayStickInicial(struct Stick* exemplo) {
  short int posi = 0;
  for (short int y = 0; y < exemplo->alturaEmPe; y++) {
    for (short int x = 0; x < exemplo->larguraEmpe; x++) {
      short int temp_x = exemplo->pontosX[0] + x;
      short int temp_y = exemplo->pontosY[0] + y;
      exemplo->pontosX[posi] = temp_x;
      exemplo->pontosY[posi] = temp_y;
      posi++;
      displayPontoReal(temp_y, temp_x);
    }
  }
}

void garantiStickLigado(Stick* exemplo){
    if(!displayCentral.getPoint(exemplo->pontosY[0], exemplo->pontosX[0]) && exemplo->inGame) {
      displayStick(exemplo);
    }
}

void garantirStickForaJogoLigado(){
  for(int i = 0; i < 6; i++)
    if(!sticks[i].inGame) apagarStick(&sticks[i]);
}

void setTemporario(int posicao){
  for (short int ponto = 0; ponto < 8; ponto++) {
    temporario.pontosX[ponto] = posicoes[posicao].pontosXEmPe[ponto];
    temporario.pontosY[ponto] = posicoes[posicao].pontosYEmPe[ponto];
  }
  temporario.deitado = false;
}

void apagarRecursosPlayer(int movimentos, int player){
  switch(movimentos){
    case 0: {
      const short int zeroX[] = {2, 3, 4, 4, 4, 4, 3, 2, 2, 2};
      const short int zeroY[] = {2, 2, 2, 3, 4, 5, 5, 5, 4, 3};
      for(int i = 0; i < 10; i++){
        short int tempX = zeroX[i]; short int tempY = zeroY[i];
        if(player == 1){
          tempX += (8 * 3);
          tempY += 8;
        }else{
          tempX += (8 * 3);
          tempY += 24;
        }
        apagarPontoRealDS(tempY,tempX);
      }
      break;
    }
    case 1:{
      const short int umX[] = {2, 3, 4, 3, 3, 3, 2};
      const short int umY[] = {2, 2, 2, 3, 4, 5, 4};
      for(int i = 0; i < 7; i++){
        short int tempX = umX[i]; short int tempY = umY[i];
        if(player == 1){
          tempX += (8 * 3);
          tempY += 8;
        }else{
          tempX += (8 * 3);
          tempY += 24;
        }
        apagarPontoRealDS(tempY,tempX);
      }
      break;
    }
    case 2:{
      const short int doisX[] = {2, 3, 4, 3, 4, 4, 3, 2};
      const short int doisY[] = {2, 2, 2, 3, 4, 5, 6, 5};
      for(int i = 0; i < 8; i++){
        short int tempX = doisX[i]; short int tempY = doisY[i];
        if(player == 1){
          tempX += (8 * 3);
          tempY += 8;
        }else{
          tempX += (8 * 3);
          tempY += 24;
        }
        apagarPontoRealDS(tempY,tempX);
      }
      break;
    }
    case 3:{
      const short int tresX[] = {2, 3, 4, 4, 4, 4, 4, 3, 2, 3, 2};
      const short int tresY[] = {1, 1, 1, 2, 3, 4, 5, 5, 5, 3, 3};
      for(int i = 0; i < 11; i++){
        short int tempX = tresX[i]; short int tempY = tresY[i];
        if(player == 1){
          tempX += (8 * 3);
          tempY += 8;
        }else{
          tempX += (8 * 3);
          tempY += 24;
        }
        apagarPontoRealDS(tempY,tempX);
      }
      break;
    }
      break;
  } 
}

void recursosPlayer(int movimentos, int player){
  switch(movimentos){
    case 0: {
      apagarRecursosPlayer(1, player);
      const short int zeroX[] = {2, 3, 4, 4, 4, 4, 3, 2, 2, 2};
      const short int zeroY[] = {2, 2, 2, 3, 4, 5, 5, 5, 4, 3};
      for(int i = 0; i < 10; i++){
        short int tempX = zeroX[i]; short int tempY = zeroY[i];
        if(player == 1){
          tempX += (8 * 3);
          tempY += 8;
        }else{
          tempX += (8 * 3);
          tempY += 24;
        }
        displayPontoRealDS(tempY,tempX);
      }
      break;
    }
    case 1:{
      apagarRecursosPlayer(2, player);
      const short int umX[] = {2, 3, 4, 3, 3, 3, 2};
      const short int umY[] = {2, 2, 2, 3, 4, 5, 4};
      for(int i = 0; i < 7; i++){
        short int tempX = umX[i]; short int tempY = umY[i];
        if(player == 1){
          tempX += (8 * 3);
          tempY += 8;
        }else{
          tempX += (8 * 3);
          tempY += 24;
        }
        displayPontoRealDS(tempY,tempX);
      }
      break;
    }
    case 2:{
      apagarRecursosPlayer(3, player);
      const short int doisX[] = {2, 3, 4, 3, 4, 4, 3, 2};
      const short int doisY[] = {2, 2, 2, 3, 4, 5, 6, 5};
      for(int i = 0; i < 8; i++){
        short int tempX = doisX[i]; short int tempY = doisY[i];
        if(player == 1){
          tempX += (8 * 3);
          tempY += 8;
        }else{
          tempX += (8 * 3);
          tempY += 24;
        }
        displayPontoRealDS(tempY,tempX);
      }
      break;
    }
    case 3:{
      apagarRecursosPlayer(0, player);
      const short int tresX[] = {2, 3, 4, 4, 4, 4, 4, 3, 2, 3, 2};
      const short int tresY[] = {1, 1, 1, 2, 3, 4, 5, 5, 5, 3, 3};
      for(int i = 0; i < 11; i++){
        short int tempX = tresX[i]; short int tempY = tresY[i];
        if(player == 1){
          tempX += (8 * 3);
          tempY += 8;
        }else{
          tempX += (8 * 3);
          tempY += 24;
        }
        displayPontoRealDS(tempY,tempX);
      }
      break;
    }
  } 
}

void apagarStickApagado(int quantidade){
  const short int palitoX[] = {1, 1, 1, 2, 2, 2};
  const short int palitoY[] = {1, 2, 3, 1, 2, 3};
  switch(quantidade){
    case 1:{
      for(short int i = 0; i < 6; i++){
        apagarPontoRealDS(palitoY[i], palitoX[i] + 24);
        apagarPontoRealDS(palitoY[i] + 16, palitoX[i] + 24);
      }
      break;
    }
    case 2:{
      for(short int i = 0; i < 6; i++){
        apagarPontoRealDS(palitoY[i], palitoX[i] + 27);
        apagarPontoRealDS(palitoY[i] + 16, palitoX[i] + 27);
      }
      break;
    break;
    }
  }
}

// Desenha um glifo 5x7 em escala 2x (10x14 pixels), com (x0, y0) no canto inferior esquerdo
void desenharGlifo(const char* const glifo[7], short int x0, short int y0){
  for(short int linha = 0; linha < 7; linha++)
    for(short int col = 0; col < 5; col++)
      if(glifo[linha][col] == '1')
        for(short int dy = 0; dy < 2; dy++)
          for(short int dx = 0; dx < 2; dx++)
            displayPontoReal(y0 + (6 - linha) * 2 + dy, x0 + col * 2 + dx);
}

void mostrarGanhador(short int ganhador){
  static const char* const letraP[7] = {
    "1111.", "1...1", "1...1", "1111.", "1....", "1....", "1...."
  };
  static const char* const numeroUm[7] = {
    "..1..", ".11..", "..1..", "..1..", "..1..", "..1..", ".111."
  };
  static const char* const numeroDois[7] = {
    ".111.", "1...1", "....1", "...1.", "..1..", ".1...", "11111"
  };
  displayCentral.clear();
  desenharGlifo(letraP, 5, 9);
  desenharGlifo(ganhador == 1 ? numeroUm : numeroDois, 17, 9);
}

void mostrarSticksApagados(int quantidade){
  const short int palitoX[] = {1, 1, 1, 2, 2, 2};
  const short int palitoY[] = {1, 2, 3, 1, 2, 3};
  switch(quantidade){
    case 0:{
      apagarStickApagado(1);
      break;
    }
    case 1:{
      apagarStickApagado(2);
      for(short int i = 0; i < 6; i++){
        displayPontoRealDS(palitoY[i], palitoX[i] + 24);
        displayPontoRealDS(palitoY[i] + 16, palitoX[i] + 24);
      }
      break;
    }
    case 2:{
      for(short int i = 0; i < 6; i++){
        displayPontoRealDS(palitoY[i], palitoX[i] + 24);
        displayPontoRealDS(palitoY[i], palitoX[i] + 27);
        displayPontoRealDS(palitoY[i] + 16, palitoX[i] + 24);
        displayPontoRealDS(palitoY[i] + 16, palitoX[i] + 27);
      }
      break;
    break;
    }
  }
}








