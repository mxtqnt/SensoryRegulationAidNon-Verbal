// Programa: Monitor Cardíaco com Display LCD 16x2 e Cálculo de BPM
// Autor: Ana Carolina dos Santos - Ana Misque
// Data: 30/09/2025
// Versão: 2.0 (Com indicador de emoção)

// Carrega a biblioteca do Display LCD
#include <LiquidCrystal.h>

// --- Definições do Display LCD ---
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// --- Caracteres Personalizados ---
byte Sorriso[8] = { B00000, B00000, B01010, B01010, B00000, B10001, B01110, B00000 };
byte Triste[8] = { B00000, B00000, B01010, B01010, B00000, B01110, B10001, B00000 };
byte Heart[8] = { B00000, B01010, B10101, B10001, B01010, B00100, B00000, B00000 };


// --- Definições do Sensor de Batimentos ---
#define sensorPin A1  // Pino de sinal do sensor
#define ledPin 13     // Pino do LED indicador

int LeituraSensor;

// Valor limiar para considerar um batimento. 
// AJUSTADO CONFORME SUA INSTRUÇÃO. Este é o valor que define o início de um pulso.
int Pulso = 509;

// --- Novas Variáveis para Cálculo de BPM ---
volatile int BPM;                  // Armazena a frequência cardíaca
volatile int IBI = 1000;           // Intervalo entre batimentos (ms). Valor inicial para 60 BPM.
volatile bool PulsoDetectado = false; // Fica 'true' quando um pulso está acontecendo
volatile unsigned long lastBeatTime = 0; // Armazena o tempo do último batimento


void setup() {
  // --- Inicialização do Display LCD ---
  lcd.begin(16, 2);
  lcd.createChar(0, Heart);
  lcd.createChar(1, Sorriso);
  lcd.createChar(2, Triste);

  // --- Inicialização do Sensor e Serial ---
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);

  // --- Prepara a tela com os elementos estáticos ---
  lcd.clear();
  
  // Posiciona os ícones de emoção nos cantos da segunda linha
  lcd.setCursor(0, 1);
  lcd.write(byte(2)); // Ícone "Triste"
  lcd.setCursor(15, 1);
  lcd.write(byte(1)); // Ícone "Sorriso"
}

void loop() {
  LeituraSensor = analogRead(sensorPin);
  Serial.println(LeituraSensor); // Use o Monitor Serial para calibrar o valor 'Pulso' se necessário

  // --- LÓGICA DE DETECÇÃO DE BATIMENTO E CÁLCULO DE BPM ---
  // Verifica se o sinal subiu acima do limiar (509) E se não estávamos em um pulso
  if (LeituraSensor > Pulso && !PulsoDetectado) {
    // Calcula o intervalo entre os batimentos (IBI)
    IBI = millis() - lastBeatTime;
    
    // Atualiza o tempo do último batimento
    lastBeatTime = millis();
    
    // Calcula o BPM (60.000ms = 1 minuto)
    BPM = 60000 / IBI;

    // Se o BPM calculado for irreal (muito alto ou baixo), ignora.
    // Faixa válida ajustada para 40 a 200 BPM
    if (BPM < 40 || BPM > 200) {
      BPM = 0; // Considera inválido
    }

    PulsoDetectado = true;      // Marca que um pulso foi detectado
    digitalWrite(ledPin, HIGH); // Acende o LED
  }

  // Se o sinal cair abaixo do limiar, reseta a flag para detectar o próximo pulso
  if (LeituraSensor < Pulso && PulsoDetectado) {
    PulsoDetectado = false;
    digitalWrite(ledPin, LOW); // Apaga o LED
  }

  // --- ATUALIZA O DISPLAY LCD ---
  lcd.setCursor(0, 0);   // Posiciona o cursor no início da primeira linha
  lcd.write(byte(0));    // Mostra o ícone de coração
  lcd.print(" ");        // Dá um espaço
  
  if (BPM > 0) {
    lcd.print(BPM);
    lcd.print(" BPM ");
  } else {
    lcd.print("Aguardando...");
  }
  
  lcd.print("       "); // Limpa o resto da linha

  // --- NOVA LÓGICA: SETA PARA EMOÇÃO ---
  if (BPM >= 60 && BPM <= 100) { // Faixa de repouso normal
    lcd.setCursor(2, 1);         // Posição da seta para o ícone triste
    lcd.print("   ");            // Limpa a área da seta "triste"
    lcd.setCursor(12, 1);        // Posição da seta para o ícone feliz
    lcd.print("-> ");            // Desenha a seta apontando para o sorriso
  } 
  else if (BPM > 100 || (BPM > 0 && BPM < 60)) { // BPM alto ou baixo
    lcd.setCursor(2, 1);         // Posição da seta para o ícone triste
    lcd.print(" <-");            // Desenha a seta apontando para o triste
    lcd.setCursor(12, 1);        // Posição da seta para o ícone feliz
    lcd.print("   ");            // Limpa a área da seta "feliz"
  }
  else { // Se não houver leitura válida de BPM
    lcd.setCursor(2, 1);         // Limpa ambas as áreas de seta
    lcd.print("            ");
  }
  
  delay(100); // Pequeno atraso para estabilidade
}
