/*
 * "SIMON-UACSA SOFTWARE"
 * Copyright (C) 2026 Lucas Gabriel Batista Correia (2026-10-22)
 *
 * Este programa é um software livre; você pode redistribuí-lo e/ou
 * modificá-lo sob os termos da Licença Pública Geral GNU (GPLv3)
 * tal como publicada pela Free Software Foundation, versão 3 da Licença.
 *
 * Este programa é distribuído na expectativa de que seja útil,
 * porém, SEM NENHUMA GARANTIA; nem mesmo a garantia implícita de
 * COMERCIABILIDADE ou ADEQUAÇÃO A UMA FINALIDADE ESPECÍFICA.
 *
 * Qualquer modificação, redistribuição ou uso comercial deste software
 * exige a manutenção explícita dos créditos dos seus criadores originais
 * tal como também os dos criadores originais de uma versão já modificada
 * e distribuida e a disponibilização do código-fonte modificado sob os termos da GPLv3.
 *
 * Veja a Licença Pública Geral GNU para mais detalhes.
 */

#include "pitches.h"

#define ARRAYLENGTH(staticArray) sizeof(staticArray) / sizeof(staticArray[0]) //arrLen

#define NOISE_CATCHER_PIN A7  // DISCONNECTED PIN!
#define SPEAKER_PIN A4
#define L_RED_PIN A0
#define L_GREEN_PIN A1
#define L_BLUE_PIN A2
#define L_YELLOW_PIN A3
#define B_START_PIN 2
#define B_RED_PIN 3
#define B_GREEN_PIN 4
#define B_BLUE_PIN 5
#define B_YELLOW_PIN 6

#define DEBOUNCE_DELAY_MS 50 // 6,10,50ms

#define SEQUENCES_DELAY_MS 200
#define SEQUENCES_INTERMISSION_DELAY_MS 500
#define MAX_GAMES 10

const uint8_t buttonPins[] = { B_RED_PIN, B_GREEN_PIN, B_BLUE_PIN, B_YELLOW_PIN };  // Rótulo dos botões = índice : vermelho, verde, azul, amarelo
const uint8_t ledPins[] = { L_RED_PIN, L_GREEN_PIN, L_BLUE_PIN, L_YELLOW_PIN };     // Rótulo dos LEDs = índice : vermelho = 0, verde = 1, azul = 2, amarelo = 3
const int tones[] = { NOTE_A3, NOTE_E3, NOTE_CS4, NOTE_E4 };                        // Tons originais do Simon. Trabalha em conjunto com as variáveis buttonPins[] e ledPins[] majoritáriamente.

uint8_t gameIndex = 0;                 // Guarda em qual fase o jogo está atualmente.
uint8_t gameSequence[MAX_GAMES] = {};  // Guarda os botões gerados, e quais devem ser pressionados ao decorrer do jogo.

/* ========== ANIMAÇÕES ========== */

void animStartGame() {  // Animação de início de partida
  for (uint8_t i = 0; i < 4; i++) {
    startFeedbacking(i);
    delay(SEQUENCES_DELAY_MS);
    stopFeedbacking(i);
  }
  delay(SEQUENCES_INTERMISSION_DELAY_MS);
}

void animSuccess() { // Animação acertou sequencia
  int victoryNotes[] = { NOTE_C4, NOTE_C5 };

  for (uint8_t i = 0; i <= 1; i++) {
    for (uint8_t j = 0; j <= 3; j++) {
      digitalWrite(ledPins[j], HIGH);
    }
    tone(SPEAKER_PIN, victoryNotes[i]);
    delay(SEQUENCES_DELAY_MS / 2);

    for (uint8_t j = 0; j <= 3; j++) {
      digitalWrite(ledPins[j], LOW);
    }

    delay(SEQUENCES_DELAY_MS / 2);
  }
  noTone(SPEAKER_PIN);
}

void animVictory() {  // Animação de vitória quando o jogo é concluído com sucesso e quando inicia o arduino tmb
  int victoryNotes[] = { NOTE_C4, NOTE_E4, NOTE_G4, NOTE_C5, NOTE_G4, NOTE_C5 };

  for (uint8_t i = 0; i < ARRAYLENGTH(victoryNotes); i++) {
    for (uint8_t j = 0; j < 4; j++) { //on
      digitalWrite(ledPins[j], HIGH);
    }

    tone(SPEAKER_PIN, victoryNotes[i]);
    delay(SEQUENCES_DELAY_MS/2);

    for (uint8_t j = 0; j < 4; j++) { //off
      digitalWrite(ledPins[j], LOW);
    }
    delay(SEQUENCES_DELAY_MS/2);
  }
  noTone(SPEAKER_PIN);
}

void animGameOver() { // Perdeu
  for (uint8_t i = 0; i < 3; i++) {
    for (uint8_t j = 0; j < 4; j++) {
      digitalWrite(ledPins[j], HIGH);
    }
    tone(SPEAKER_PIN, NOTE_A2);  // Nota grave de erro
    delay(SEQUENCES_DELAY_MS);

    for (uint8_t j = 0; j < 4; j++) {
      digitalWrite(ledPins[j], LOW);
    }
    noTone(SPEAKER_PIN);
    delay(SEQUENCES_DELAY_MS);
  }
}

/* ========== LÓGICA DO SIMON ========== */

void startFeedbacking(uint8_t ledIndex) {  // Acende o LED e toca o tom
  digitalWrite(ledPins[ledIndex], HIGH);
  tone(SPEAKER_PIN, tones[ledIndex]);
}

void stopFeedbacking(uint8_t ledIndex) {  // Apaga o LED e para o tom
  digitalWrite(ledPins[ledIndex], LOW);
  noTone(SPEAKER_PIN);
}

uint8_t listenToButtonPress() {  // Aguarda e lê todos os botões retornando o index do botão pressionado.
  while (true) {
    for (uint8_t i = 0; i <= 3; i++)  // Loop em referência ao ciclo de todos os botões do jogo (4).
    {
      // Verifica se um botão foi pressionado
      if (digitalRead(buttonPins[i]) == LOW) {

        // Aguarda o usuário soltar o botão completamente
        startFeedbacking(i);
        delay(DEBOUNCE_DELAY_MS);
        while (digitalRead(buttonPins[i]) == LOW) {
          delay(DEBOUNCE_DELAY_MS);
        }
        delay(DEBOUNCE_DELAY_MS);
        stopFeedbacking(i);

        return i;
      }
    }
  }
}

void playGameSequence() {  // Reproduz a sequência atual do jogo para o jogador memorizar
  for (int i = 0; i <= gameIndex; i++) {
    startFeedbacking(gameSequence[i]);
    delay(SEQUENCES_DELAY_MS);
    stopFeedbacking(gameSequence[i]);
    delay(SEQUENCES_DELAY_MS);
  }
}

void resetGame() { // Limpa o espaco na memoria RAM da array e zera o contador de fase do simon
  memset(gameSequence, 0, sizeof(gameSequence));
  gameIndex = 0;
}

bool checkGameSequence() {  // Checa se a sequência reproduzida pelo jogador é com a esperada msm
  for (int i = 0; i <= gameIndex; i++) {
    uint8_t expectedForButtonIndex = gameSequence[i];
    uint8_t playedButtonIndex = listenToButtonPress();

    if (expectedForButtonIndex != playedButtonIndex) {
      return false;
    }
  }
  return true;
}

/* ========== ARDUINO ========== */

void setup() {
  pinMode(B_START_PIN, INPUT_PULLUP);
  pinMode(SPEAKER_PIN, OUTPUT);
  for (uint8_t i = 0; i <= 3; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);  // Configura os pinos dos botões com resistor de pull-up interno
    pinMode(ledPins[i], OUTPUT);           // Configura os pinos dos LEDs como saída
  }
  animVictory();  // arduino started
}

void loop() {

  if (digitalRead(B_START_PIN) == LOW) { // botao start
    randomSeed(analogRead(NOISE_CATCHER_PIN));  // Define seed aleatória baseada no ruído de uma porta analógica não conectada a nenhum módulo ou componente eletrônico
    resetGame();
    animStartGame();

    for (uint8_t i = 0; i < MAX_GAMES; i++) {
      gameSequence[gameIndex] = random(0, 4);
      playGameSequence();
      bool didPerfectSequence = checkGameSequence();

      if (!didPerfectSequence) { // "não" / inverso do resultado: !true = false, !false = true.
        animGameOver();
        break;
      }

      animSuccess();
      gameIndex++;

      if (gameIndex >= MAX_GAMES) {
        delay(SEQUENCES_DELAY_MS);
        animVictory();
        delay(SEQUENCES_DELAY_MS);
        animGameOver();
        break;
      }

      delay(SEQUENCES_INTERMISSION_DELAY_MS);
    }
  }

  delay(DEBOUNCE_DELAY_MS);
}