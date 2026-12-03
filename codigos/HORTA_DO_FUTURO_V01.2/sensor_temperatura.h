#ifndef SENSOR_TEMPERATURA_H
#define SENSOR_TEMPERATURA_H

#include <DHT.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "config.h"
#include "dados.h"

/*
 * sensor_temperatura.h - Leitura do DHT22 (ar, GPIO 4) e DS18B20 (agua, GPIO 13 via 1-Wire)
 * O DS18B20 usa resistor pull-up externo de 4,7k (ou 2x10k em paralelo) para 3,3V.
 * Apos 3 leituras invalidas seguidas, o sensor e marcado como offline no diagnostico.
 */
#define TIPO_DHT DHT22

DHT dht(PINO_DHT, TIPO_DHT);
OneWire barramentoTemperatura(PINO_DS18B20);
DallasTemperature sensorAgua(&barramentoTemperatura);

void iniciarSensoresTemperatura() {
    dht.begin();
    sensorAgua.begin();
    Serial.println("Sensores de temperatura (Ar e Agua) preparados.");
}

int falhasDHT = 0;
int falhasDS18 = 0;

void lerTemperatura() {
    float tempAr = dht.readTemperature();
    float umidAr = dht.readHumidity();

    bool dhtOkAgora = (!isnan(tempAr) && tempAr > -10.0 && tempAr < 80.0 &&
                       !isnan(umidAr) && umidAr >= 0.0 && umidAr <= 100.0);
    if (dhtOkAgora) {
        ambiente.temperaturaAr = tempAr;
        ambiente.umidadeAr = umidAr;
        falhasDHT = 0;
        dhtOnline = true;
    } else {
        falhasDHT++;
        if (falhasDHT >= 3) dhtOnline = false;
    }

    sensorAgua.requestTemperatures();
    float tempAguaLida = sensorAgua.getTempCByIndex(0);
    // Filtra erro -127.0 C (desconectado) ou 85.0 C (reset de energia)
    if (tempAguaLida > -20.0 && tempAguaLida < 80.0) {
        solucao.temperaturaAgua = tempAguaLida;
        falhasDS18 = 0;
        ds18Online = true;
    } else {
        falhasDS18++;
        if (falhasDS18 >= 3) ds18Online = false;
    }
}

#endif
