// ARDUINO 2 (direita, escravo): detecta gols e mostra o placar recebido
#include <SoftwareSerial.h>
SoftwareSerial conversa(11, 12);   // RX, TX

const int LIMITE_GOL = 50;         // cm (ajuste na mesa real)
const char* NUMEROS[8] = {"ABCDEF", "BC", "ABDEG", "ABCDG",
                          "BCFG", "ACDFG", "ACDEFG", "ABC"};
bool bola = false;

void mostrar(int n) {
  for (int i = 0; i < 7; i++)
    digitalWrite(2 + i, strchr(NUMEROS[n], 'A' + i) ? LOW : HIGH);  // anodo comum
}

void setup() {
  for (int pino = 2; pino <= 9; pino++) pinMode(pino, OUTPUT);
  pinMode(10, INPUT);
  Serial.begin(9600);
  conversa.begin(9600);
  mostrar(0);
}

void loop() {
  if (conversa.available()) {
    char c = conversa.read();
    if (c >= '0' && c <= '7') mostrar(c - '0');
  }

  digitalWrite(9, LOW);
  delayMicroseconds(2);
  digitalWrite(9, HIGH);
  delayMicroseconds(10);
  digitalWrite(9, LOW);
  long t = pulseIn(10, HIGH, 30000);
  float cm = t * 0.0343 / 2;

  if (t > 0 && cm < LIMITE_GOL && !bola) {
    bola = true;
    conversa.write('G');
    Serial.println("Sensor da direita viu a bola");
  }
  if (t == 0 || cm > LIMITE_GOL + 10) bola = false;
  delay(60);
}
