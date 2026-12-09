#include "comunicacion.h"

void iniciarComunicacion() {
    Serial1.begin(9600);
}

char recibirComando() {

    if (Serial1.available() > 0) {

        char comando = Serial1.read();

        comando = toupper(comando);

        if (comando == 'B' ||
            comando == 'I' ||
            comando == 'L' ||
            comando == 'R' ||
            comando == 'S') {

            return comando;
        }
    }

    return '\0';
}