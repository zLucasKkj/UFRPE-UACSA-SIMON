# 🎮 UFRPE-UACSA-SIMON

> Brinquedo educativo baseado no clássico jogo de memória **Simon (Genius)**, desenvolvido para estimular o aprendizado **STEM** (*Science, Technology, Engineering and Mathematics*) em crianças de 6 a 8 anos de idade.

[![Simulação Wokwi](https://img.shields.io/badge/Simulador-Wokwi-blue?style=for-the-badge&logo=arduino)](https://wokwi.com/projects/480064363610528769)
[![Licença GPLv3](https://img.shields.io/badge/Licença-GPLv3-green?style=for-the-badge)](https://www.gnu.org/licenses/gpl-3.0)
[![Plataforma Arduino](https://img.shields.io/badge/Hardware-Arduino_Nano-00979D?style=for-the-badge&logo=arduino)](https://www.arduino.cc/)

---

## 📖 Sobre o Projeto

Este projeto foi desenvolvido por estudantes do **1º período de Engenharia Eletrônica** da **Universidade Federal Rural de Pernambuco — Unidade Acadêmica do Cabo de Santo Agostinho (UFRPE - UACSA)**.

Proposto pelo **Prof. Dr. Fernando Gonçalves de Almeida Neto**, o desafio consistiu em projetar e construir um brinquedo educativo interativo aplicando na prática os fundamentos repassados em sala de aula.

* **Início do projeto:** 30 de agosto de 2026
* **Apresentação e entrega final:** 27 de novembro de 2026
* **Público-alvo:** Crianças de 6 a 8 anos (estímulo cognitivo, memória sequencial, coordenação motora e percepção audiovisual)

---

## 🎯 Simulação do projeto

Teste, jogue e modifique por completo o funcionamento do circuito e do código através do Wokwi:

👉 **[Acessar Projeto no Wokwi](https://wokwi.com/projects/480064363610528769)**

---

## 🛠️ Arquitetura de Hardware

O circuito foi projetado no **KiCad** utilizando um **Arduino Nano V3** como componente principal.

### Lista de Materiais (BOM)
* **1x** Microcontrolador Arduino Nano
* **4x** LEDs difusos de 5mm (Vermelho, Verde, Azul e Amarelo)
* **4x** Resistores de 220Ω (limitadores de corrente para os LEDs)
* **5x** Push-buttons / Chaves tácteis (4 cores + 1 botão Start)
* **1x** Chave gangorra/deslizante Liga/Desliga (`SWITCH_ON_OFF`)
* **1x** Alto-falante / Speaker
* **1x** Transistor NPN **BC337** (driver de acionamento de áudio)
* **1x** Capacitor eletrolítico 1000μF 16V (estabilização de alimentação)
* **1x** Diodo retificador (proteção contra inversão de polaridade)
* **1x** Antena/fio flutuante no pino `A7` (geração de entropia via ruído eletromagnético)
* **Fonte de alimentação:** 5VDC a 12VDC (sendo projetado para para uma bateria de 9V)

### Pinagem (Pinout)

| Componente | Pino Arduino | Modo | Observação |
| :--- | :---: | :---: | :--- |
| **LED Vermelho** | `A0` | `OUTPUT` | Índice `0` (`NOTE_A3` - 220 Hz) |
| **LED Verde** | `A1` | `OUTPUT` | Índice `1` (`NOTE_E3` - 165 Hz) |
| **LED Azul** | `A2` | `OUTPUT` | Índice `2` (`NOTE_CS4` - 277 Hz) |
| **LED Amarelo** | `A3` | `OUTPUT` | Índice `3` (`NOTE_E4` - 330 Hz) |
| **Speaker (Áudio)** | `A4` | `OUTPUT` | Saída PWM/Tone via transistor BC337 |
| **Sensor de Ruído** | `A7` | `INPUT` | Pino desconectado para `randomSeed()` |
| **Botão Start** | `D2` | `INPUT_PULLUP` | Inicia/reinicia a partida |
| **Botão Vermelho** | `D3` | `INPUT_PULLUP` | Correspondente ao LED Vermelho |
| **Botão Verde** | `D4` | `INPUT_PULLUP` | Correspondente ao LED Verde |
| **Botão Azul** | `D5` | `INPUT_PULLUP` | Correspondente ao LED Azul |
| **Botão Amarelo** | `D6` | `INPUT_PULLUP` | Correspondente ao LED Amarelo |

---

## 💻 Funcionamento do Software

O firmware foi escrito em C/C++ para Arduino (`Arduino/Arduino.ino`) com header de frequências musicais (`Arduino/pitches.h`):

1. **Inicialização:** Ao ligar, todos os botões são configurados com resistores de *pull-up* internos e uma melodia de boas-vindas (`animVictory`) é executada.
2. **Pseudoaleatoriedade Aprimorada:** Ao pressionar o botão **Start**, o sistema lê o ruído elétrico analógico do pino `A7` para gerar uma semente imprevisível (`randomSeed`), garantindo sequências diferentes a cada partida.
3. **Progressão de Fases:** O jogo possui rodada máxima configurada através da definição `MAX_GAMES`. A cada rodada acertada, o sistema emite um sinal sonoro/visual de confirmação (`animSuccess`) e adiciona um novo passo aleatório à sequência.
5. **Feedback e Debounce:** Possui tratamento de *debounce* por software (`50 ms`) e aguarda a liberação completa da tecla antes de registrar a próxima jogada.

---

## 📂 Estrutura do Repositório

```text
UFRPE-UACSA-SIMON/
├── Arduino/
│   ├── Arduino.ino              # Código-fonte principal do jogo
│   └── pitches.h                # Header de frequências das notas musicais
├── KiCad/
│   ├── UACSASIMON.kicad_pro     # Arquivo de projeto do KiCad
│   ├── UACSASIMON.kicad_sch     # Esquemático eletrônico completo
│   ├── UACSASIMON.kicad_prl     # Configurações locais do projeto
│   ├── pagelayout_logo.kicad_wks# Template customizado da folha (UFRPE/UACSA)
│   ├── UACSA_Logo.bmp           # Logotipo da UACSA
│   └── UFRPE.bmp                # Brasão da UFRPE
├── SCHEMATIC.pdf                # Esquemática elétrica do projeto
├── SIMPLIFIED-FLOWCHART.svg     # Fluxograma simplificado da lógica do código
└── README.md                    # Documentação do projeto
