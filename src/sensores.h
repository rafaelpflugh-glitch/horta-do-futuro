#ifndef SENSORES_H
#define SENSORES_H

#include <Arduino.h>
#include <DHT.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "config.h"
#include "dados.h"

DHT dht(PINO_DHT, DHT22);
OneWire oneWire(PINO_DS18B20);
DallasTemperature sensors(&oneWire);

void iniciarSensores() {
    dht.begin();
    sensors.begin();
    pinMode(PINO_PH, INPUT);
    pinMode(PINO_NIVEL, INPUT_PULLUP);
    Serial.println("Sensores físicos inicializados.");
}

void lerSensores() {
    ambiente.temperaturaAr = dht.readTemperature();
    ambiente.umidadeAr = dht.readHumidity();

    if (isnan(ambiente.temperaturaAr)) ambiente.temperaturaAr = 24.5;
    if (isnan(ambiente.umidadeAr)) ambiente.umidadeAr = 60.0;

    sensors.requestTemperatures();
    float tAgua = sensors.getTempCByIndex(0);
    solucao.temperaturaAgua = (tAgua == DEVICE_DISCONNECTED_C) ? 22.0 : tAgua;

    int leituraPh = analogRead(PINO_PH);
    solucao.ph = map(leituraPh, 0, 4095, 0, 140) / 10.0;

    solucao.ec = 1.4; // Valor base/calibragem atual
    solucao.nivelOK = (digitalRead(PINO_NIVEL) == HIGH);
}

#endif
