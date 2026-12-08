# Placar eletrônico: pebolim + air hockey

Projeto acadêmico de robótica. O jogo mistura pebolim e air hockey. O tema são os clubes Sport, Náutico e Santa Cruz.

Este repositório tem a parte eletrônica: detecção de gols e placar. O circuito foi simulado no Tinkercad.

![Circuito no Tinkercad](imagens/circuito.png)

## Como funciona

```mermaid
flowchart LR
  A[Bola no sensor da esquerda] --> B[Ponto da direita]
  C[Bola no sensor da direita] --> D[Arduino 2 envia G]
  D --> E[Ponto da esquerda]
  B --> F{Alguém fez 7?}
  E --> F
  F -- Sim --> G[Espera 3 s e zera os dois]
  F -- Não --> H[Jogo continua]
```

O Arduino 1 guarda o placar oficial. O Arduino 2 detecta gols e mostra o número que recebe.

## Componentes

| Quantidade | Item |
|---|---|
| 2 | Arduino Uno R3 |
| 1 | Protoboard |
| 2 | Display de 7 segmentos, **ânodo comum** |
| 2 | Sensor ultrassônico HC-SR04 |
| 14 | Resistor de 220 Ω |
| vários | Jumpers |

## Ligações (iguais nos dois Arduinos)

| Peça | Pino da peça | Arduino |
|---|---|---|
| Display | A, B, C, D, E, F, G (um resistor em cada) | 2, 3, 4, 5, 6, 7, 8 |
| Display | COM (os dois) | 5V |
| Sensor | VCC / GND | 5V / GND |
| Sensor | TRIG / ECHO | 9 / 10 |

O ponto decimal do display fica desligado.

### Entre os Arduinos

| Arduino 1 | Arduino 2 |
|---|---|
| 12 (TX) | 11 (RX) |
| 11 (RX) | 12 (TX) |
| GND | GND |

**Atenção:** nunca ligue o 5V de um Arduino no 5V do outro.

Na protoboard, o Arduino 1 usa os trilhos de baixo. O Arduino 2 usa os trilhos de cima.

## Como rodar no Tinkercad

1. Monte o circuito.
2. Marque os dois displays como **Anode**.
3. Cole `arduino1_mestre/arduino1_mestre.ino` no Arduino da esquerda.
4. Cole `arduino2_escravo/arduino2_escravo.ino` no Arduino da direita.
5. Inicie a simulação.
6. Clique em um sensor e aproxime a bolinha.
7. Afaste a bolinha antes do próximo gol.

## Antes da montagem física

- Ajuste `LIMITE_GOL` nos dois códigos. O valor 50 cm serve para a simulação.
- Teste a bola em alta velocidade. O sensor pode não perceber a passagem.
- Encaixe o display e os resistores na protoboard.