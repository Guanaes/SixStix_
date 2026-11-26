#include "borda.h"

void borda() {
  for ( short int i = 0; i < 32; i++) {
    if (i == 0 || i == 31) {
      for ( short int j = 0; j < 32; j++) {
        displayPontoReal(j, i);
      }
    }
    if (i < 10 || i > 20) {
      displayPontoReal(0, i);
      displayPontoReal(31, i);
    }
  }
}