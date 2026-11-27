
# 🐱 Kitty Run Deluxe

![Language](https://img.shields.io/badge/Language-C%2B%2B-blue)
![Platform](https://img.shields.io/badge/Platform-Arduino-00979D)
![Display](https://img.shields.io/badge/Display-OLED%20128x64-lightgrey)
![Category](https://img.shields.io/badge/Category-Embedded%20Systems-purple)

**Languages:** English | [Português](#versão-em-português)

## 🇺🇸 English Version

### 📖 Overview

Kitty Run Deluxe is an interactive endless runner game developed
in C++ for the Arduino Uno platform.

The project was developed as part of the Embedded Systems course
(CRSC05) of the Computer Science undergraduate program at the
Federal University of Itajubá (UNIFEI), Brazil.

The player controls a kitten that must jump over obstacles and
collect fish while the game progressively increases in difficulty.

The project integrates hardware and software through analog input
processing, graphical rendering, game physics, collision detection,
sound effects and persistent high-score storage.

### 🎮 Game Features

- Automatic side-scrolling gameplay.
- Two types of jumps: normal and high.
- Analog joystick controls.
- Small and large obstacles.
- Collectible fish positioned at different heights.
- Animated kitten sprite.
- Procedurally drawn graphical elements.
- Progressive difficulty with six levels.
- Real-time score display.
- Sound effects through a passive buzzer.
- Persistent high-score storage using EEPROM.
- Initial menu and Game Over screen.
- Game restart functionality.

### 🛠️ Technologies and Tools

| Technology | Purpose |
|---|---|
| C++ | Game logic and embedded programming |
| Arduino IDE | Development, compilation and upload |
| Arduino Uno | Microcontroller platform |
| U8g2 | OLED graphics and rendering |
| Wire | I²C communication |
| EEPROM | Non-volatile high-score storage |

### 🔌 Hardware Components

| Component | Purpose |
|---|---|
| Arduino Uno | Executes the game and controls peripherals |
| OLED SSD1309 (128 × 64) | Displays graphics, sprites and text |
| Analog joystick | Controls jumps and game start/restart |
| Passive buzzer | Plays sound effects |
| Breadboard | Supports circuit assembly |
| Jumper wires | Connect electronic components |

### ⚡ Circuit Connections

| Device | Signal | Arduino Pin |
|---|---|---|
| OLED | SDA | A4 |
| OLED | SCL | A5 |
| OLED | RES | D4 |
| Joystick | VRy | A1 |
| Joystick | SW | D8 |
| Buzzer | Signal | D9 |

The joystick's horizontal axis (VRx) is not used.

The circuit requires power and ground connections.
The prototype uses 5V power for the joystick and OLED module.
Verify the voltage compatibility of your specific OLED module
before assembling the circuit.

### 🕹️ Gameplay and Controls

The kitten remains at a fixed horizontal position while the
environment moves from right to left.

The player uses the vertical axis of the analog joystick to
perform normal or high jumps.

The joystick button is used to start or restart the game.

The main objective is to collect as many fish as possible while
avoiding obstacles.

- Each collected fish increases the score by one point.
- Colliding with an obstacle ends the game.
- The highest score is stored in EEPROM.
- The movement speed increases every 15 seconds.

### ⚙️ Technical Implementation

#### Jump Physics

Vertical movement is implemented using a simplified discrete
physics model based on vertical velocity and constant gravity.

```cpp
deslocamentoY += velocidadeY;
velocidadeY += GRAVIDADE;
```

The game uses different initial velocities for normal and high
jumps.

| Parameter | Value |
|---|---:|
| Gravity | 1 |
| Normal jump initial velocity | -10 |
| High jump initial velocity | -13 |
| Physics update interval | 45 ms |

Jump physics is updated independently of the scenery movement.

#### Collision Detection

Collision detection is implemented using Axis-Aligned Bounding
Boxes (AABB).

The algorithm checks whether the rectangular boundaries of two
objects overlap on both the horizontal and vertical axes.

The method is used for:

- Detecting collisions between the kitten and obstacles.
- Detecting contact between the kitten and collectible fish.

A collision with an obstacle triggers the Game Over state.
Contact with a fish increases the score and repositions the
collectible.

#### Graphics and Sprite Rendering

The graphical elements are drawn using the U8g2 library and
geometric primitives rather than external image assets.

The graphical implementation includes:

- Circles and filled circles.
- Lines and individual pixels.
- Triangles.
- Rectangles and rounded rectangles.
- Animated character and ground elements.

| Sprite | Description |
|---|---|
| Kitten | Character with a two-frame running animation |
| Small box | 12 × 12 pixel obstacle |
| Large box | 20 × 24 pixel obstacle |
| Fish | Collectible with a circular body and triangular tail |
| Ground | Animated scrolling surface |

The OLED display uses page-based rendering:

```cpp
oled.firstPage();

do {
    desenharChao();
    // Draw character and other game elements.
} while (oled.nextPage());
```

This approach helps reduce framebuffer memory requirements
on resource-constrained embedded systems.

#### Progressive Difficulty

The difficulty level is determined by the player's survival time.

Every 15 seconds, the movement speed of obstacles, collectibles
and ground elements increases, up to level 6.

| Level | Survival Time | Objects (px/frame) | Ground (px/frame) |
|---:|---|---:|---:|
| 1 | 0–15 s | 2 | 3 |
| 2 | 15–30 s | 3 | 4 |
| 3 | 30–45 s | 4 | 5 |
| 4 | 45–60 s | 5 | 6 |
| 5 | 60–75 s | 6 | 7 |
| 6 | ≥ 75 s | 7 | 8 |

Restarting the game restores the initial difficulty and
movement speeds.

#### Persistent High Score

The EEPROM library is used to preserve the highest score
even after the Arduino is powered off.

The game retrieves the saved record during initialization
and updates it whenever the previous high score is surpassed.

#### Game State Management

The game is organized into three main states:

1. Initial menu.
2. Active gameplay.
3. Game Over.

The main loop manages input processing, physics updates,
animations, object movement, collision detection, scoring
and display rendering.

### 🚀 Getting Started

#### Prerequisites

- Arduino Uno.
- Arduino IDE.
- Hardware components listed above.
- U8g2 library installed in Arduino IDE.

The Wire and EEPROM libraries are available through the
standard Arduino AVR environment.

#### Installation

1. Download or clone this repository.
2. Open the Arduino sketch (.ino) in Arduino IDE.
3. Install the U8g2 library using the Library Manager.
4. Assemble the circuit according to the pin configuration.
5. Connect the Arduino Uno to your computer via USB.
6. Select Arduino Uno and the corresponding serial port.
7. Compile and upload the sketch.
8. Press the joystick button to start playing.

### 🧠 Skills Demonstrated

- C++ programming.
- Embedded systems development.
- Microcontroller programming.
- Hardware-software integration.
- Analog and digital input processing.
- I²C communication.
- Game physics and collision detection.
- Graphical rendering and animation.
- Non-volatile memory management.
- Game state management.

### 🎓 Academic Context

- **University:** Federal University of Itajubá (UNIFEI)
- **Degree:** Computer Science
- **Course:** Embedded Systems (CRSC05)
- **Project:** Kitty Run Deluxe
- **Author:** Julia Barcellos Paiva

---

## Versão em Português

### 📖 Sobre o Projeto

Kitty Run Deluxe é um jogo interativo do gênero endless runner,
desenvolvido em C++ para a plataforma Arduino Uno.

O projeto foi desenvolvido como parte da disciplina de Sistemas
Embarcados (CRSC05) do curso de Ciência da Computação da
Universidade Federal de Itajubá (UNIFEI).

O jogador controla um gatinho que deve saltar sobre obstáculos
e coletar peixinhos enquanto a dificuldade aumenta
progressivamente.

O projeto integra hardware e software por meio do processamento
de entradas analógicas, renderização gráfica, física de saltos,
detecção de colisões, efeitos sonoros e armazenamento persistente
do recorde.

### 🎮 Funcionalidades

- Corrida automática com deslocamento horizontal do cenário.
- Dois tipos de salto: normal e alto.
- Controle por joystick analógico.
- Obstáculos de diferentes tamanhos.
- Peixinhos coletáveis posicionados em diferentes alturas.
- Sprite animado do gatinho.
- Elementos gráficos desenhados por código.
- Dificuldade progressiva com seis níveis.
- Exibição da pontuação em tempo real.
- Efeitos sonoros por meio de buzzer passivo.
- Armazenamento permanente do recorde na EEPROM.
- Menu inicial e tela de Game Over.
- Reinício da partida.

### 🛠️ Tecnologias e Ferramentas

| Tecnologia | Finalidade |
|---|---|
| C++ | Lógica do jogo e programação embarcada |
| Arduino IDE | Desenvolvimento, compilação e gravação |
| Arduino Uno | Plataforma microcontrolada |
| U8g2 | Renderização gráfica no OLED |
| Wire | Comunicação I²C |
| EEPROM | Armazenamento não volátil do recorde |

### 🔌 Componentes de Hardware

| Componente | Finalidade |
|---|---|
| Arduino Uno | Executa o jogo e controla os periféricos |
| OLED SSD1309 (128 × 64) | Exibe gráficos, sprites e textos |
| Joystick analógico | Controla os saltos e o início/reinício |
| Buzzer passivo | Reproduz efeitos sonoros |
| Protoboard | Permite a montagem do circuito |
| Jumpers | Realizam as conexões elétricas |

### ⚡ Conexões do Circuito

| Dispositivo | Sinal | Pino do Arduino |
|---|---|---|
| OLED | SDA | A4 |
| OLED | SCL | A5 |
| OLED | RES | D4 |
| Joystick | VRy | A1 |
| Joystick | SW | D8 |
| Buzzer | Sinal | D9 |

O eixo horizontal do joystick (VRx) não é utilizado.

O circuito necessita de conexões de alimentação e GND.
O protótipo utiliza alimentação de 5V para o joystick e o OLED.
Verifique a compatibilidade de tensão do seu módulo OLED
antes de realizar a montagem.

### 🕹️ Mecânicas e Controles

O gatinho permanece em uma posição horizontal fixa enquanto
o cenário se desloca da direita para a esquerda.

O jogador utiliza o eixo vertical do joystick analógico para
realizar saltos normais ou altos.

O botão do joystick é utilizado para iniciar ou reiniciar
a partida.

O objetivo principal é coletar a maior quantidade possível
de peixinhos sem colidir com os obstáculos.

- Cada peixinho coletado acrescenta um ponto.
- A colisão com um obstáculo encerra a partida.
- O recorde é armazenado na EEPROM.
- A velocidade aumenta a cada 15 segundos.

### ⚙️ Implementação Técnica

#### Física dos Saltos

A movimentação vertical é implementada por meio de um modelo
simplificado de física discreta, baseado na velocidade vertical
e em uma constante gravitacional.

```cpp
deslocamentoY += velocidadeY;
velocidadeY += GRAVIDADE;
```

Os saltos normais e altos utilizam diferentes velocidades
verticais iniciais.

| Parâmetro | Valor |
|---|---:|
| Gravidade | 1 |
| Velocidade inicial do salto normal | -10 |
| Velocidade inicial do salto alto | -13 |
| Intervalo de atualização da física | 45 ms |

A física dos saltos é atualizada independentemente da
movimentação do cenário.

#### Detecção de Colisões

A detecção de colisões utiliza o método Axis-Aligned Bounding
Boxes (AABB).

O algoritmo verifica a sobreposição de áreas retangulares
nos eixos horizontal e vertical.

O método é utilizado para:

- Detectar colisões entre o gatinho e os obstáculos.
- Detectar o contato entre o gatinho e os peixinhos coletáveis.

A colisão com um obstáculo provoca o Game Over.
O contato com um peixinho incrementa a pontuação e
reposiciona o coletável.

#### Renderização Gráfica e Sprites

Os elementos gráficos são desenhados utilizando a biblioteca
U8g2 e primitivas geométricas, sem depender de imagens externas.

A implementação utiliza:

- Círculos e círculos preenchidos.
- Linhas e pixels individuais.
- Triângulos.
- Retângulos e retângulos arredondados.
- Elementos animados do personagem e do cenário.

| Sprite | Descrição |
|---|---|
| Gatinho | Personagem com dois quadros de animação |
| Caixa pequena | Obstáculo de 12 × 12 pixels |
| Caixa grande | Obstáculo de 20 × 24 pixels |
| Peixinho | Coletável com corpo circular e cauda triangular |
| Chão | Superfície animada com deslocamento horizontal |

O display OLED utiliza renderização por páginas:

```cpp
oled.firstPage();

do {
    desenharChao();
    // Desenha o personagem e os demais elementos.
} while (oled.nextPage());
```

Essa abordagem contribui para reduzir a memória necessária
ao armazenamento do framebuffer em sistemas embarcados
com recursos limitados.

#### Dificuldade Progressiva

O nível de dificuldade é determinado pelo tempo de
sobrevivência do jogador.

A cada 15 segundos, a velocidade de deslocamento dos
obstáculos, peixinhos e chão aumenta, até o nível máximo 6.

| Nível | Tempo de jogo | Objetos (px/frame) | Chão (px/frame) |
|---:|---|---:|---:|
| 1 | 0–15 s | 2 | 3 |
| 2 | 15–30 s | 3 | 4 |
| 3 | 30–45 s | 4 | 5 |
| 4 | 45–60 s | 5 | 6 |
| 5 | 60–75 s | 6 | 7 |
| 6 | ≥ 75 s | 7 | 8 |

Ao reiniciar a partida, o nível de dificuldade e as
velocidades retornam aos valores iniciais.

#### Armazenamento Permanente do Recorde

A biblioteca EEPROM é utilizada para preservar a maior
pontuação mesmo após o desligamento do Arduino.

O recorde é recuperado durante a inicialização e atualizado
sempre que a pontuação anterior é superada.

#### Gerenciamento dos Estados do Jogo

O jogo é organizado em três estados principais:

1. Menu inicial.
2. Partida em andamento.
3. Game Over.

O loop principal gerencia a leitura das entradas, atualização
da física, animações, movimentação dos objetos, detecção de
colisões, pontuação e renderização no display.

### 🚀 Como Executar

#### Pré-requisitos

- Arduino Uno.
- Arduino IDE.
- Componentes de hardware listados anteriormente.
- Biblioteca U8g2 instalada no Arduino IDE.

As bibliotecas Wire e EEPROM estão disponíveis no ambiente
Arduino AVR padrão.

#### Instalação

1. Baixe ou clone este repositório.
2. Abra o arquivo .ino no Arduino IDE.
3. Instale a biblioteca U8g2 pelo Gerenciador de Bibliotecas.
4. Monte o circuito conforme a tabela de conexões.
5. Conecte o Arduino Uno ao computador via USB.
6. Selecione a placa Arduino Uno e a porta serial correspondente.
7. Compile e envie o código para o microcontrolador.
8. Pressione o botão do joystick para iniciar o jogo.

### 🧠 Competências Demonstradas

- Programação em C++.
- Desenvolvimento de sistemas embarcados.
- Programação de microcontroladores.
- Integração entre hardware e software.
- Processamento de entradas analógicas e digitais.
- Comunicação I²C.
- Física de jogos e detecção de colisões.
- Renderização gráfica e animação.
- Gerenciamento de memória não volátil.
- Gerenciamento de estados do jogo.

### 🎓 Contexto Acadêmico

- **Universidade:** Universidade Federal de Itajubá (UNIFEI)
- **Curso:** Ciência da Computação
- **Disciplina:** Sistemas Embarcados (CRSC05)
- **Projeto:** Kitty Run Deluxe
- **Autora:** Julia Barcellos Paiva

---

## 📚 References / Referências

- [U8g2 Reference Manual](https://github.com/olikraus/u8g2/wiki/u8g2reference)
- [U8g2 Setup Tutorial](https://github.com/olikraus/u8g2/wiki/setup_tutorial)
- [U8g2 C++/Arduino Setup](https://github.com/olikraus/u8g2/wiki/u8g2setupcpp)
