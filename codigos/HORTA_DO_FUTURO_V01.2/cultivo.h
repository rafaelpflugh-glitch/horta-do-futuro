#ifndef CULTIVO_H
#define CULTIVO_H

#include <Arduino.h>
#include "config.h"
#include "dados.h"

Planta alface = {
    "ALFACE",
    "VEGETATIVO",
    5.5, 6.5,
    1.0, 1.8,
    18.0, 26.0,
    18.0, 26.0,
    50.0, 80.0,
    16,
    6, 0,
    15, 15,
    10.0
};

void carregarAlface() {
    cultivoAtual = alface;
}

bool carregarCultivoPorNome(const String& nome) {
    String n = nome;
    n.toUpperCase();
    if (n.indexOf("ALFACE") >= 0) { carregarAlface(); return true; }
    return false;
}

// Alterna a fase de crescimento (MUDA -> VEGETATIVO -> FLORACAO) preservando a cultura ativa
void alternarFaseCultivo() {
    if (cultivoAtual.fase == "MUDA") {
        cultivoAtual.fase = "VEGETATIVO";
        cultivoAtual.horasLuz = 16;
        cultivoAtual.ecMin = 1.0; cultivoAtual.ecMax = 1.8;
        cultivoAtual.umidadeMin = 50.0; cultivoAtual.umidadeMax = 80.0;
    } else if (cultivoAtual.fase == "VEGETATIVO") {
        cultivoAtual.fase = "FLORACAO";
        cultivoAtual.horasLuz = 12;
        cultivoAtual.ecMin = 1.4; cultivoAtual.ecMax = 2.2;
        cultivoAtual.umidadeMin = 50.0; cultivoAtual.umidadeMax = 70.0;
    } else {
        cultivoAtual.fase = "MUDA";
        cultivoAtual.horasLuz = 14;
        cultivoAtual.ecMin = 0.6; cultivoAtual.ecMax = 1.0;
        cultivoAtual.umidadeMin = 65.0; cultivoAtual.umidadeMax = 85.0;
    }
}

void alternarCultivoPadrao() {
    alternarFaseCultivo();
}

void iniciarCultivo() {
    carregarAlface();
    Serial.println("Cultivo padrao carregado: ALFACE (outras culturas podem ser cadastradas no App/Gemeo).");
}

#endif
