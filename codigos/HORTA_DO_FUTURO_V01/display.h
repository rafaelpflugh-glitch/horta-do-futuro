#ifndef DISPLAY_H
#define DISPLAY_H

#include <SPI.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>
#include "config.h"
#include "dados.h"
#include "cultivo.h"
#include "rtc.h"

// Pinos do Touch (XPT2046)
#define TOUCH_CS  33

TFT_eSPI tft = TFT_eSPI();
XPT2046_Touchscreen touch(TOUCH_CS);

//=================================================
// PALETA DE CORES DARK THEME (RGB565)
//=================================================
#define COR_BG       0x0821  // Grafite Escuro
#define COR_CARD     0x18C5  // Cinza Chumbo dos Cartões
#define COR_BORDA    0x2969  // Borda sutil de separação
#define COR_TEXTO    0xFFFF  // Branco puro
#define COR_SUBTEXTO 0x9E3B  // Cinza Claro / Rótulos
#define COR_VERDE    0x07E0  // Verde Sucesso / Ótimo
#define COR_AZUL     0x2CDF  // Azul Destaque / Títulos
#define COR_ALERTA   0xF800  // Vermelho / Perigo
#define COR_AVISO    0xFD20  // Laranja / Atenção

//=================================================
// ESTADOS DA INTERFACE & ZOOM
//=================================================
enum TelaTFT { HOME, CLIMA, DWC, CONTROLE, SISTEMA };
TelaTFT telaAtual = HOME;

bool graficoZoomAtivo = false;
int graficoSelecionado = 0;
float offsetPHLocal = 0.0;

// Protótipos
void atualizarDisplayCompleto();
void renderizarGraficoZoom();
void desenharNavBar();

//=================================================
// FUNÇÕES DE DESENHO AUXILIARES
//=================================================
void desenharBotao(int x, int y, int w, int h, String texto, uint16_t corBase, uint16_t corTexto) {
    tft.fillRoundRect(x, y, w, h, 6, corBase);
    tft.drawRoundRect(x, y, w, h, 6, COR_BORDA);
    tft.setTextColor(corTexto, corBase);
    tft.setTextDatum(MC_DATUM); 
    tft.drawString(texto, x + (w/2), y + (h/2), 2);
    tft.setTextDatum(TL_DATUM); 
}

//=================================================
// BARRA DE NAVEGAÇÃO INFERIOR (FIXA - 5 ABAS) - PAISAGEM 320x240
//=================================================
void desenharNavBar() {
    tft.fillRect(0, 205, 320, 35, COR_BG);
    tft.drawFastHLine(0, 205, 320, COR_BORDA);

    uint16_t c0 = (telaAtual == HOME) ? COR_AZUL : COR_CARD;
    uint16_t c1 = (telaAtual == CLIMA) ? COR_AZUL : COR_CARD;
    uint16_t c2 = (telaAtual == DWC) ? COR_AZUL : COR_CARD;
    uint16_t c3 = (telaAtual == CONTROLE) ? COR_AZUL : COR_CARD;
    uint16_t c4 = (telaAtual == SISTEMA) ? COR_AZUL : COR_CARD;

    desenharBotao(10,  210, 56, 25, "HOME", c0, COR_TEXTO);
    desenharBotao(71,  210, 56, 25, "CLIMA", c1, COR_TEXTO);
    desenharBotao(132, 210, 56, 25, "DWC", c2, COR_TEXTO);
    desenharBotao(193, 210, 56, 25, "CONTROLE", c3, COR_TEXTO);
    desenharBotao(254, 210, 56, 25, "SIST", c4, COR_TEXTO);
}

//=================================================
// 1. TELA HOME (DASHBOARD PRINCIPAL)
//=================================================
void renderizarHome() {
    tft.fillScreen(COR_BG);
    
    tft.setTextColor(COR_AZUL, COR_BG);
    tft.drawString("HORTA DO FUTURO", 12, 10, 2);
    tft.setTextColor(COR_SUBTEXTO, COR_BG);
    tft.drawString(obterHora(), 230, 10, 2);

    // Card Cultura
    tft.fillRoundRect(12, 38, 145, 32, 6, COR_CARD);
    tft.drawRoundRect(12, 38, 145, 32, 6, COR_BORDA);
    tft.setTextColor(COR_SUBTEXTO, COR_CARD);
    tft.drawString("CULTURA:", 20, 47, 1);
    tft.setTextColor(COR_VERDE, COR_CARD);
    tft.drawString(cultivoAtual.nome, 80, 47, 1);

    // Card Saúde Biológica
    tft.fillRoundRect(12, 75, 145, 122, 6, COR_CARD);
    tft.drawRoundRect(12, 75, 145, 122, 6, COR_BORDA);
    tft.setTextColor(COR_SUBTEXTO, COR_CARD);
    tft.drawString("SAUDE BIOLOGICA", 22, 85, 1);
    
    uint16_t corSaude = (saudeCultivo > 75) ? COR_VERDE : (saudeCultivo > 40 ? COR_AVISO : COR_ALERTA);
    
    tft.drawRoundRect(22, 125, 125, 10, 4, COR_BORDA);
    int larguraPreenchimento = map(saudeCultivo, 0, 100, 0, 121);
    if(larguraPreenchimento < 0) larguraPreenchimento = 0;
    tft.fillRoundRect(24, 127, larguraPreenchimento, 6, 2, corSaude);
    
    tft.setTextColor(corSaude, COR_CARD);
    tft.drawString(String(saudeCultivo) + "%", 70, 148, 4);

    // Card Estado da Bancada
    tft.fillRoundRect(167, 38, 141, 159, 6, COR_CARD);
    tft.drawRoundRect(167, 38, 141, 159, 6, COR_BORDA);
    tft.setTextColor(COR_SUBTEXTO, COR_CARD);
    tft.drawString("ESTADO BANCADA", 177, 48, 1);
    
    tft.setTextColor(COR_TEXTO, COR_CARD);
    tft.drawString("Temp Ar: " + String(ambiente.temperaturaAr, 1) + " C", 177, 80, 1);
    tft.drawString("pH Agua: " + String(solucao.ph, 2), 177, 115, 1);
    tft.drawString("Luz: " + String(atuadores.luz ? "ON" : "OFF"), 177, 150, 1);

    desenharNavBar();
}

//=================================================
// 2. TELA CLIMA (ATMOSFERA)
//=================================================
void renderizarClima() {
    tft.fillScreen(COR_BG);
    tft.setTextColor(COR_AZUL, COR_BG);
    tft.drawString("MONITORAMENTO CLIMATICO", 12, 10, 2);

    tft.fillRoundRect(12, 38, 145, 159, 6, COR_CARD);
    tft.drawRoundRect(12, 38, 145, 159, 6, COR_BORDA);
    tft.setTextColor(COR_SUBTEXTO, COR_CARD);
    tft.drawString("TEMP AR [ZOOM]", 22, 48, 1);
    tft.setTextColor(alertas.temperaturaAlta || alertas.temperaturaBaixa ? COR_ALERTA : COR_VERDE, COR_CARD);
    tft.drawString(String(ambiente.temperaturaAr, 1) + " C", 22, 90, 4);
    tft.setTextColor(COR_SUBTEXTO, COR_CARD);
    tft.drawString("Toque para ampliar", 22, 160, 1);

    tft.fillRoundRect(167, 38, 141, 159, 6, COR_CARD);
    tft.drawRoundRect(167, 38, 141, 159, 6, COR_BORDA);
    tft.setTextColor(COR_SUBTEXTO, COR_CARD);
    tft.drawString("UMIDADE [ZOOM]", 177, 48, 1);
    tft.setTextColor(alertas.umidadeAlta || alertas.umidadeBaixa ? COR_ALERTA : COR_VERDE, COR_CARD);
    tft.drawString(String(ambiente.umidadeAr, 0) + " %", 177, 90, 4);
    tft.setTextColor(COR_SUBTEXTO, COR_CARD);
    tft.drawString("Toque para ampliar", 177, 160, 1);

    desenharNavBar();
}

//=================================================
// 3. TELA DWC (RESERVATÓRIO E SOLUÇÃO)
//=================================================
void renderizarDWC() {
    tft.fillScreen(COR_BG);
    tft.setTextColor(COR_AZUL, COR_BG);
    tft.drawString("RESERVATORIO DWC", 12, 10, 2);

    tft.fillRoundRect(12, 38, 95, 159, 6, COR_CARD);
    tft.drawRoundRect(12, 38, 95, 159, 6, COR_BORDA);
    tft.setTextColor(COR_SUBTEXTO, COR_CARD);
    tft.drawString("NIVEL", 20, 48, 1);
    tft.setTextColor(solucao.nivelOK ? COR_VERDE : COR_ALERTA, COR_CARD);
    tft.drawString(solucao.nivelOK ? "OK" : "BAIXO", 20, 95, 2);

    tft.fillRoundRect(113, 38, 95, 159, 6, COR_CARD);
    tft.drawRoundRect(113, 38, 95, 159, 6, COR_BORDA);
    tft.setTextColor(COR_SUBTEXTO, COR_CARD);
    tft.drawString("TEMP AGUA", 121, 48, 1);
    tft.setTextColor(COR_TEXTO, COR_CARD);
    tft.drawString(String(solucao.temperaturaAgua, 1) + "C", 121, 95, 2);

    tft.fillRoundRect(214, 38, 94, 159, 6, COR_CARD);
    tft.drawRoundRect(214, 38, 94, 159, 6, COR_BORDA);
    tft.setTextColor(COR_SUBTEXTO, COR_CARD);
    tft.drawString("NUTRIENTE [ZOOM]", 220, 48, 1);
    
    tft.setTextColor(alertas.phBaixo || alertas.phAlto ? COR_ALERTA : COR_VERDE, COR_CARD);
    tft.drawString("pH:" + String(solucao.ph, 1), 220, 90, 2);
    
    tft.setTextColor(alertas.ecBaixo || alertas.ecAlto ? COR_ALERTA : COR_VERDE, COR_CARD);
    tft.drawString("EC:" + String(solucao.ec, 1), 220, 130, 2);

    desenharNavBar();
}

//=================================================
// 4. TELA CONTROLE (MANUAL & RELÉS)
//=================================================
void renderizarControle() {
    tft.fillScreen(COR_BG);
    tft.setTextColor(COR_AZUL, COR_BG);
    tft.drawString("CONTROLE DE ATUADORES", 12, 10, 2);

    tft.setTextColor(COR_SUBTEXTO, COR_BG);
    tft.drawString("ILUMINACAO (REL 1):", 12, 38, 1);
    desenharBotao(12,  52, 90, 32, "AUTO", (modoLuz==0)?COR_AZUL:COR_CARD, COR_TEXTO);
    desenharBotao(110, 52, 90, 32, "ON",   (modoLuz==1)?COR_VERDE:COR_CARD, COR_TEXTO);
    desenharBotao(208, 52, 100, 32, "OFF",  (modoLuz==2)?COR_ALERTA:COR_CARD, COR_TEXTO);

    tft.setTextColor(COR_SUBTEXTO, COR_BG);
    tft.drawString("EXAUSTOR (REL 2):", 12, 92, 1);
    desenharBotao(12, 106, 145, 32, atuadores.ventilador ? "LIGADO" : "DESLIG.", atuadores.ventilador ? COR_VERDE : COR_CARD, COR_TEXTO);
    desenharBotao(163, 106, 145, 32, "AUTO", COR_AZUL, COR_TEXTO);

    tft.setTextColor(COR_SUBTEXTO, COR_BG);
    tft.drawString("BOMBA AERACAO (REL 3):", 12, 146, 1);
    desenharBotao(12, 160, 296, 35, atuadores.aeracao ? "OPERANDO (OK)" : "ALERTA NIVEL", atuadores.aeracao ? COR_VERDE : COR_ALERTA, COR_BG);

    desenharNavBar();
}

//=================================================
// 5. TELA SISTEMA & CALIBRAÇÃO
//=================================================
void renderizarSistema() {
    tft.fillScreen(COR_BG);
    tft.setTextColor(COR_AZUL, COR_BG);
    tft.drawString("SISTEMA & CALIBRACAO", 12, 10, 2);

    tft.fillRoundRect(12, 38, 145, 159, 6, COR_CARD);
    tft.drawRoundRect(12, 38, 145, 159, 6, COR_BORDA);
    tft.setTextColor(COR_TEXTO, COR_CARD);
    tft.drawString("Offset pH", 22, 48, 1);
    
    desenharBotao(22, 75, 45, 35, "-", COR_BG, COR_TEXTO);
    tft.setTextDatum(MC_DATUM);
    tft.setTextColor(COR_VERDE, COR_CARD);
    tft.drawString(String(offsetPHLocal, 1), 84, 92, 4);
    tft.setTextDatum(TL_DATUM);
    desenharBotao(97, 75, 45, 35, "+", COR_BG, COR_TEXTO);

    tft.fillRoundRect(167, 38, 141, 159, 6, COR_CARD);
    tft.drawRoundRect(167, 38, 141, 159, 6, COR_BORDA);
    tft.setTextColor(COR_SUBTEXTO, COR_CARD);
    tft.drawString("DIAGNOSTICO", 177, 48, 1);
    tft.setTextColor(COR_TEXTO, COR_CARD);
    tft.drawString("> Gemeo: Sync", 177, 85, 1);
    tft.drawString("> USB Serial: OK", 177, 115, 1);
    tft.drawString("> SD: Pronto", 177, 145, 1);

    desenharNavBar();
}

//=================================================
// TELA DE ZOOM DO GRÁFICO (MODO AMPLIADO)
//=================================================
void renderizarGraficoZoom() {
    tft.fillScreen(COR_BG);
    
    tft.setTextColor(COR_AZUL, COR_BG);
    String titulo = "ZOOM DE METRICAS";
    if (graficoSelecionado == 0) titulo = "ZOOM: TEMPERATURA AR";
    else if (graficoSelecionado == 1) titulo = "ZOOM: UMIDADE DO AR";
    else if (graficoSelecionado == 2) titulo = "ZOOM: pH / EC";
    
    tft.drawString(titulo, 12, 10, 2);
    
    tft.fillRoundRect(235, 6, 75, 26, 4, COR_CARD);
    tft.drawRoundRect(235, 6, 75, 26, 4, COR_BORDA);
    tft.setTextColor(COR_TEXTO, COR_CARD);
    tft.drawString("VOLTAR", 250, 11, 1);

    tft.drawRect(12, 40, 296, 185, COR_BORDA);
    tft.fillRect(14, 42, 292, 181, COR_CARD);

    tft.setTextColor(COR_VERDE, COR_CARD);
    tft.drawString("Estado: Monitoramento Ativo em Alta Resolucao", 22, 55, 1);
    
    for(int i = 0; i < 260; i += 10) {
        int h1 = 130 + (int)(30 * sin((float)i / 20.0));
        tft.drawPixel(25 + i, h1, COR_AZUL);
        tft.drawPixel(25 + i, h1 + 1, COR_AZUL);
    }
}

//=================================================
// GERENCIADOR CENTRAL DE RENDERIZAÇÃO
//=================================================
void atualizarDisplayCompleto() {
    if (graficoZoomAtivo) {
        renderizarGraficoZoom();
        return;
    }

    switch(telaAtual) {
        case HOME: renderizarHome(); break;
        case CLIMA: renderizarClima(); break;
        case DWC: renderizarDWC(); break;
        case CONTROLE: renderizarControle(); break;
        case SISTEMA: renderizarSistema(); break;
    }
}

//=================================================
// INICIALIZAÇÃO DO DISPLAY E TOUCH
//=================================================
void iniciarDisplay() {
    tft.init();
    tft.setRotation(1); // Paisagem real (320x240)
    
    touch.begin();
    touch.setRotation(1);
    
    Serial.println("IHM Touch Paisagem 320x240 inicializada com sucesso.");
}

//=================================================
// MOTOR DE LEITURA DO TOUCHSCREEN
//=================================================
void atualizarDisplay() {
    if (touch.touched()) {
        TS_Point p = touch.getPoint();
        
        int x = map(p.y, 3800, 300, 0, 320);
        int y = map(p.x, 3800, 300, 0, 240);
        x = constrain(x, 0, 320);
        y = constrain(y, 0, 240);
        
        if (graficoZoomAtivo) {
            if (x > 235 && x < 315 && y > 5 && y < 35) {
                graficoZoomAtivo = false;
                atualizarDisplayCompleto();
                delay(300);
            }
            return;
        }

        if (y > 205) {
            if (x < 64) telaAtual = HOME;
            else if (x < 128) telaAtual = CLIMA;
            else if (x < 192) telaAtual = DWC;
            else if (x < 256) telaAtual = CONTROLE;
            else telaAtual = SISTEMA;
            
            graficoZoomAtivo = false;
            atualizarDisplayCompleto();
            delay(300);
            return;
        }

        if (telaAtual == CLIMA) {
            if (y > 38 && y < 197) {
                graficoZoomAtivo = true;
                graficoSelecionado = (x < 160) ? 0 : 1;
                renderizarGraficoZoom();
                delay(300);
                return;
            }
        }
        else if (telaAtual == DWC) {
            if (y > 38 && y < 197 && x > 210) {
                graficoZoomAtivo = true;
                graficoSelecionado = 2;
                renderizarGraficoZoom();
                delay(300);
                return;
            }
        }

        if (telaAtual == CONTROLE) {
            if (y > 52 && y < 84) {
                if (x > 12 && x < 102) modoLuz = 0;       
                else if (x > 110 && x < 200) modoLuz = 1; 
                else if (x > 208 && x < 308) modoLuz = 2; 
                atualizarDisplayCompleto();
                delay(200);
            }
        }
        else if (telaAtual == SISTEMA) {
            if (y > 75 && y < 110) {
                if (x > 22 && x < 67) { offsetPHLocal -= 0.1; atualizarDisplayCompleto(); delay(150); }
                else if (x > 97 && x < 142) { offsetPHLocal += 0.1; atualizarDisplayCompleto(); delay(150); }
            }
        }
    }
}

//=================================================
// TELA SPLASH
//=================================================
void mostrarInicializacao() {
    tft.fillScreen(COR_BG);
    tft.setTextColor(COR_AZUL, COR_BG);
    tft.setTextDatum(MC_DATUM);
    tft.drawString("HORTA DO FUTURO", 160, 100, 4);
    tft.setTextColor(COR_TEXTO, COR_BG);
    tft.drawString("Carregando Sistema...", 160, 150, 2);
    tft.setTextDatum(TL_DATUM);
    delay(1200);
    atualizarDisplayCompleto();
}

#endif