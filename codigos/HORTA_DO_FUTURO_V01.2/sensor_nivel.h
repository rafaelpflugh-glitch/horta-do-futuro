#ifndef SENSOR_NIVEL_H
#define SENSOR_NIVEL_H

#include "config.h"
#include "dados.h"

int contadorDebounceNivel = 0;
bool ultimoEstadoBrutoNivel = true;

void iniciarSensorNivel() {
    pinMode(PINO_NIVEL, INPUT_PULLUP);
    bool leituraInicial = (digitalRead(PINO_NIVEL) == LOW);
    solucao.nivelOK = leituraInicial;
    solucao.nivelPercentual = leituraInicial ? 100.0 : 0.0;
    ultimoEstadoBrutoNivel = leituraInicial;
    contadorDebounceNivel = 0;
    Serial.println("Sensor de nivel (Boia com debounce) preparado.");
}

void lerNivel() {
    // Debounce de 3 leituras consecutivas para ignorar ondulações do retorno em cascata DWC
    bool estadoBruto = (digitalRead(PINO_NIVEL) == LOW);
    if (estadoBruto == ultimoEstadoBrutoNivel) {
        if (contadorDebounceNivel < 3) contadorDebounceNivel++;
    } else {
        ultimoEstadoBrutoNivel = estadoBruto;
        contadorDebounceNivel = 1;
    }

    if (contadorDebounceNivel >= 3) {
        solucao.nivelOK = estadoBruto;
        solucao.nivelPercentual = estadoBruto ? 100.0 : 0.0;
    }
}

#endif
