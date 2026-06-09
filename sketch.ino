#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Definição dos Pinos
const int PIN_POT = A0;      
const int PIN_VERDE = 5;     
const int PIN_VERMELHO = 6;  
const int PIN_RELE = 7;      
const int PIN_BUZZER = 8;    

// Limiares de Operação
const int KP_PRE_ALERTA = 5; // Início da instabilidade solar
const int KP_CRITICO = 7;    // Ponto de corte e isolamento

// Controle de tempo para o pisca gradual (sem travar o Arduino)
unsigned long tempoAnteriorBlink = 0;
bool estadoLedVermelho = false;

void setup() {
  pinMode(PIN_VERDE, OUTPUT);
  pinMode(PIN_VERMELHO, OUTPUT);
  pinMode(PIN_RELE, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_POT, INPUT);

  lcd.init();
  lcd.backlight();
  
  lcd.setCursor(0, 0);
  lcd.print("GRIDSHIELD v2.0");
  lcd.setCursor(0, 1);
  lcd.print("GLOBAL SOLUTION");
  delay(1500);
  lcd.clear();
}

void loop() {
  unsigned long tempoAtual = millis();
  
  int valorPot = analogRead(PIN_POT);
  int indiceKp = map(valorPot, 0, 1023, 0, 9);
  int ventoSolar = map(valorPot, 0, 1023, 300, 1200); 

  // ==========================================
  // ESTÁGIO 3: MODO CRÍTICO (Kp >= 7)
  // ==========================================
  if (indiceKp >= KP_CRITICO) {
    digitalWrite(PIN_RELE, LOW);          // ISOLA O GRID PREVENTIVAMENTE
    digitalWrite(PIN_VERDE, LOW);         // Apaga o verde
    digitalWrite(PIN_VERMELHO, HIGH);     // LED VERMELHO ESTÁTICO (Aceso direto)
    tone(PIN_BUZZER, 880);                // Alarme sonoro contínuo
    
    lcd.setCursor(0, 0);
    lcd.print("! ALERTA: CME ! ");
    lcd.setCursor(0, 1);
    lcd.print("ISOLADO | Kp: ");
    lcd.print(indiceKp);
    lcd.print("  ");
  } 
  // ==========================================
  // ESTÁGIO 2: MODO PRÉ-ALERTA GRADUAL (Kp 5 e 6)
  // ==========================================
  else if (indiceKp >= KP_PRE_ALERTA) {
    digitalWrite(PIN_RELE, HIGH);         // Grid ainda ativo
    digitalWrite(PIN_VERDE, HIGH);        // Verde continua ligado
    noTone(PIN_BUZZER);                   // Sem som ainda para não alarmar à toa
    
    // Define a velocidade do pisca: se Kp for 5 pisca a cada 400ms (lento). Se for 6, a cada 150ms (rápido).
    int intervaloBlink = (indiceKp == 5) ? 400 : 150;
    
    if (tempoAtual - tempoAnteriorBlink >= intervaloBlink) {
      tempoAnteriorBlink = tempoAtual;
      estadoLedVermelho = !estadoLedVermelho;
      digitalWrite(PIN_VERMELHO, estadoLedVermelho);
    }
    
    lcd.setCursor(0, 0);
    lcd.print("Vento: ");
    lcd.print(ventoSolar);
    lcd.print(" km/s  ");
    
    lcd.setCursor(0, 1);
    lcd.print("PRE-AVISO | Kp:");
    lcd.print(indiceKp);
  }
  // ==========================================
  // ESTÁGIO 1: MODO ESTÁTICO SEGURO (Kp < 5)
  // ==========================================
  else {
    digitalWrite(PIN_RELE, HIGH);         // Grid ativo e seguro
    digitalWrite(PIN_VERDE, HIGH);        // Verde aceso fixo
    digitalWrite(PIN_VERMELHO, LOW);      // Vermelho totalmente apagado
    noTone(PIN_BUZZER);                   // Silêncio total
    
    lcd.setCursor(0, 0);
    lcd.print("Vento: ");
    lcd.print(ventoSolar);
    lcd.print(" km/s  ");
    
    lcd.setCursor(0, 1);
    lcd.print("Grid:OK | Kp: ");
    lcd.print(indiceKp);
    lcd.print(" ");
  }
}
