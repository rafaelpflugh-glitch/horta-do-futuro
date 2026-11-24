#ifndef SD_CARD_H
#define SD_CARD_H

#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include "config.h"
#include "dados.h"

void iniciarSD() {
    if (!SD.begin(5)) { // Ajuste o pino CS se necessário
        Serial.println("[AVISO] Cartão SD não detectado ou falha na inicialização.");
    } else {
        Serial.println("[SUCESSO] Cartão SD pronto para gravação Black Box.");
    }
}

void salvarLogSD() {
    File arquivo = SD.open("/telemetria.csv", FILE_APPEND);
    if (arquivo) {
        arquivo.print(millis());
        arquivo.print(",");
        arquivo.print(ambiente.temperaturaAr);
        arquivo.print(",");
        arquivo.print(ambiente.umidadeAr);
        arquivo.print(",");
        arquivo.print(solucao.temperaturaAgua);
        arquivo.print(",");
        arquivo.print(solucao.ph);
        arquivo.print(",");
        arquivo.println(solucao.ec);
        arquivo.close();
    }
}

#endif
