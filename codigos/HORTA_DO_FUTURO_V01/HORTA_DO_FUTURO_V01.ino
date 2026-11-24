#include <SPI.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>

// MUDE ESTE NÚMERO PARA O PINO ONDE LIGOU O T_CS DA SUA TELA!
#define TOUCH_CS 18

// Cria os objetos da tela e do touch
TFT_eSPI tft = TFT_eSPI(); 
XPT2046_Touchscreen ts(TOUCH_CS);

void setup() {
  Serial.begin(115200);
  Serial.println("Iniciando Teste da Tela...");

  // 1. Inicia o Touch PRIMEIRO (Evita que o touch trave a imagem da tela)
  ts.begin();
  ts.setRotation(1);

  // 2. Inicia a Tela TFT
  tft.init();
  tft.setRotation(1); // Orientação paisagem (deitada)
  
  // 3. Pisca cores para testar os píxeis e a comunicação
  tft.fillScreen(TFT_RED);
  delay(500);
  tft.fillScreen(TFT_GREEN);
  delay(500);
  tft.fillScreen(TFT_BLUE);
  delay(500);
  
  // 4. Fundo preto e escreve os textos de teste
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  
  // Fonte 4 é um tamanho médio nativo da biblioteca
  tft.drawString("HORTA DO FUTURO", 10, 20, 4);
  
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.drawString("Display TFT: OK!", 10, 60, 4);
  tft.drawString("Toque na tela...", 10, 140, 4);
  
  Serial.println("Configuracao da tela concluida!");
}

void loop() {
  // Se detetar um toque físico na tela
  if (ts.touched()) {
    TS_Point p = ts.getPoint(); // Captura as coordenadas
    
    // Desenha um retângulo preto para apagar o texto anterior do toque
    tft.fillRect(10, 100, 300, 30, TFT_BLACK); 
    
    // Escreve as novas coordenadas de toque em amarelo
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    String txt = "Touch X: " + String(p.x) + " Y: " + String(p.y);
    tft.drawString(txt, 10, 100, 4);
    
    // Também envia para o Monitor Serial
    Serial.println(txt);
    
    delay(100); // Pequena pausa para estabilizar a leitura
  }
}