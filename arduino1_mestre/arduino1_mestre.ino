// ARDUINO 1 (esquerda, mestre): guarda o placar oficial
#include <SoftwareSerial.h>
SoftwareSerial conversa(11, 12);   // RX, TX

const int LIMITE_GOL = 50;         // cm (ajuste na mesa real)
const char* NUMEROS[8] = {"ABCDEF", "BC", "ABDEG", "ABCDG",
                          "BCFG", "ACDFG", "ACDEFG", "ABC"};
int p1 = 0;   // placar da esquerda
int p2 = 0;   // placar da direita
bool bola = false;

void atualizar() {
  for (int i = 0; i < 7; i++)
    digitalWrite(2 + i, strchr(NUMEROS[p1], 'A' + i) ? LOW : HIGH);  // anodo comum
  conversa.write('0' + p2);
  Serial.print(p1);
  Serial.print(" x ");
  Serial.println(p2);
}

void ponto(int jogador) {
  if (jogador == 1) p1++;
  if (jogador == 2) p2++;
  atualizar();

  if (p1 == 7 || p2 == 7) {        // alguem venceu
    delay(3000);
    p1 = 0;
    p2 = 0;
    atualizar();
    while (conversa.available()) conversa.read();  // ignora gols da pausa
  }
}

void setup() {
  for (int pino = 2; pino <= 9; pino++) pinMode(pino, OUTPUT);
  pinMode(10, INPUT);
  Serial.begin(9600);
  conversa.begin(9600);
  atualizar();
}

void loop() {
  // sensor da DIREITA avisou: ponto da ESQUERDA
  if (conversa.available() && conversa.read() == 'G') ponto(1);

  digitalWrite(9, LOW);
  delayMicroseconds(2);
  digitalWrite(9, HIGH);
  delayMicroseconds(10);
  digitalWrite(9, LOW);
  long t = pulseIn(10, HIGH, 30000);
  float cm = t * 0.0343 / 2;

  // sensor da ESQUERDA: ponto da DIREITA
  if (t > 0 && cm < LIMITE_GOL && !bola) {
    bola = true;
    ponto(2);
  }
  if (t == 0 || cm > LIMITE_GOL + 10) bola = false;
  delay(60);
}