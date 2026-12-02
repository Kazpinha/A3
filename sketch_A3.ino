#include <Servo.h>

// Pinos
const int PINO_TRIG  = 7;
const int PINO_ECHO  = 6;
const int PINO_SERVO = 9;

// Configurações
const int DISTANCIA_DETECCAO = 20;              // cm: abaixo disso, há alguém usando
const int ANGULO_FECHADA     = 0;               // graus
const int ANGULO_ABERTA      = 40;             // graus
const unsigned long TEMPO_ATRASO_FECHAR = 2000; // ms de espera após o usuário sair

Servo tampa;

bool lixeiraAberta = false;
unsigned long instanteUltimaPresenca = 0;

// Mede a distância em cm
long medirDistancia() {
  digitalWrite(PINO_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PINO_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PINO_TRIG, LOW);

  long duracao = pulseIn(PINO_ECHO, HIGH, 30000); // timeout de 30 ms

  if (duracao == 0) {
    return 999; // sem eco = nada por perto
  }
  return duracao * 0.034 / 2;
}

void abrirTampa() {
  tampa.write(ANGULO_ABERTA);
  lixeiraAberta = true;
  Serial.println("Lixeira ABERTA");
}

void fecharTampa() {
  tampa.write(ANGULO_FECHADA);
  lixeiraAberta = false;
  Serial.println("Lixeira FECHADA");
}

void setup() {
  Serial.begin(9600);

  pinMode(PINO_TRIG, OUTPUT);
  pinMode(PINO_ECHO, INPUT);

  tampa.attach(PINO_SERVO);
  tampa.write(ANGULO_FECHADA);
}

void loop() {
  long distancia = medirDistancia();
  bool temAlguemPerto = (distancia > 0 && distancia < DISTANCIA_DETECCAO);

  if (temAlguemPerto) {
    instanteUltimaPresenca = millis();   // atualiza enquanto houver alguém

    if (!lixeiraAberta) {
      abrirTampa();
    }
  } else {
    // Ninguém por perto: fecha após o tempo de espera
    if (lixeiraAberta && (millis() - instanteUltimaPresenca > TEMPO_ATRASO_FECHAR)) {
      fecharTampa();
    }
  }

  delay(100);
}