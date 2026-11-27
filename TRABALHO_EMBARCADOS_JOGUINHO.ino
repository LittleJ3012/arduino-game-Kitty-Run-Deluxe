//JULIA BARCELLOS PAIVA -- 2022010393
//TRABALHO DE SISTEMAS EMBARCADOS
//KITTY RUN DELUXE

//INCLUSÃO DAS BIBLIOTECAS NECESSÁRIAS 

#include <Wire.h> //implementa a comunicação I²C, utilizada para enviar informações ao OLED.
#include <U8g2lib.h> //fornece as funções gráficas para desenhar os elementos do jogo
#include <EEPROM.h> // Permite salvar e recuperar o recorde permanentemente

// CONFIGURAÇÃO DO OLED
// OLED SSD1309 128x64 I2C
// RES conectado ao pino D4
U8G2_SSD1309_128X64_NONAME0_1_HW_I2C oled(
  U8G2_R0,
  U8X8_PIN_NONE
);

const int PIN_RESET = 4; //Pino do RES do OLED

// CONTROLE DO JOYSTICK
const int PIN_JOYSTICK_Y = A1; // Eixo vertical do joystick

const int PIN_JOYSTICK_SW = 8; // Botão SW do joystick para reiniciar a partida

const int PIN_BUZZER = 9; // Configuração do buzzer passivo (para efeitos sonoros do joguinho)

bool menuInicial = true; // CONTROLE DO MENU INICIAL

const int CHAO_Y = 58; 

const int LIMIAR_PULO = 200; // Limite para detectar movimento para cima
const int LIMIAR_PULO_ALTO = 800;// Limite para detectar movimento para baixo

// FÍSICA DO SALTO
int deslocamentoY = 0;
int velocidadeY = 0;

bool pulando = false;
bool joystickLiberado = true;

const int GRAVIDADE = 1;

// Intensidade dos dois tipos de salto
const int FORCA_PULO = -10;
const int FORCA_PULO_ALTO = -13;

unsigned long ultimaFisicaPulo = 0; // Controle independente da atualização da física

const unsigned long INTERVALO_FISICA_PULO = 45;

// CONTROLE DOS FRAMES
unsigned long ultimoFrame = 0;

const unsigned long INTERVALO_FRAME = 35;

//  ANIMAÇÃO DA CORRIDA
bool quadroCorrida = false;

unsigned long ultimaAnimacao = 0;

const unsigned long INTERVALO_CORRIDA = 100; //Controla a velocidade da animação das perninhas do gatinho

//Animação do chão
int deslocamentoChao = 0;

const int ESPACAMENTO_CHAO = 16;
int VELOCIDADE_CHAO = 3;

// MOVIMENTAÇÃO DA CAIXA PEQUENA
int caixaX = 128;

const int CAIXA_LARGURA = 12;
const int CAIXA_ALTURA = 12;

int VELOCIDADE_CAIXA = 2;

bool caixaAtiva = true;

const int DISTANCIA_MINIMA = 140;
const int DISTANCIA_MAXIMA = 220;

// MOVIMENTAÇÃO DA CAIXA GRANDE
const int CAIXA_GRANDE_LARGURA = 20;
const int CAIXA_GRANDE_ALTURA = 24;

// Indica qual obstáculo está aparecendo
// false = caixa pequena
// true = caixa grande
bool caixaGrandeAtiva = false;

 // MOVIMENTAÇÃO DOS PEIXINHOS
int peixeX = 150;
int peixeY = 34;
int VELOCIDADE_PEIXE = 2;

const int DISTANCIA_MINIMA_PEIXE = 150;
const int DISTANCIA_MAXIMA_PEIXE = 260;

bool peixeAtivo = true; // Indica se o peixinho está disponível para coleta
unsigned int peixesColetados = 0;// Contador de peixinhos coletados
unsigned int recordePeixes = 0; // SISTEMA DE RECORDE PERMANENTE

// Endereços utilizados para armazenar o recorde na EEPROM
const int ENDERECO_MARCADOR = 0;
const int ENDERECO_RECORDE = 1;

const byte MARCADOR_RECORDE = 0xA7; // Identifica se a EEPROM já foi inicializada pelo jogo

// CONTROLE DO ESTADO DO JOGO
// false: partida em andamento
// true: partida encerrada
bool gameOver = false;

// Controle do botão do joystick
// Evita vários reinícios enquanto o botão estiver pressionado
bool botaoLiberado = true;

// Controle de debounce do botão
bool ultimaLeituraBotao = HIGH;
bool estadoEstavelBotao = HIGH;

unsigned long ultimaMudancaBotao = 0;

const unsigned long DEBOUNCE_BOTAO = 30;

// ÁREA DE COLISÃO DO GATINHO
// Considera o corpinho e as patinhas.
// Não inclui o rabinho, os bigodes ou a cabeça.
const int GATO_X = 36;
const int GATO_LARGURA = 22;

const int GATO_Y = 43;
const int GATO_ALTURA = 16;

 // SISTEMA DE DIFICULDADE PROGRESSIVA
int nivelDificuldade = 1; // Nível atual de dificuldade do jogo
unsigned long inicioPartida = 0; // Momento em que a partida começou
const unsigned long INTERVALO_DIFICULDADE = 15000UL; // Intervalo entre os aumentos de dificuldade (15 segundos)
const int NIVEL_MAXIMO = 6; // Limite máximo de dificuldade

void setup() {

  // Configuração do reset do OLED
  pinMode(PIN_RESET, OUTPUT);

  // Entrada analógica do joystick
  pinMode(PIN_JOYSTICK_Y, INPUT);

  // Botão do joystick com resistor pull-up interno
  pinMode(PIN_JOYSTICK_SW, INPUT_PULLUP);

  // Reset manual do display
  digitalWrite(PIN_RESET, LOW);
  delay(20);

  digitalWrite(PIN_RESET, HIGH);
  delay(100);

  // Inicializa o OLED
  oled.begin();

  //Configuração do Buzzer
  pinMode(PIN_BUZZER, OUTPUT);

  // Inicializa o gerador de números aleatórios
  // Utiliza a entrada analógica A2, que está desconectada
  randomSeed(analogRead(A2));

  // Sorteia os primeiros obstáculos e peixinhos
  posicionarObjetosIniciais();

  // Recupera o recorde salvo na EEPROM
  carregarRecorde();

  // Exibe o menu inicial ao ligar o Arduino
  desenharMenuInicial();
}




// DESENHO DO MENU INICIAL
void desenharMenuInicial() {

  oled.firstPage();

  do {

    // Moldura do menu
    oled.drawFrame(0, 0, 128, 64);

    // Título do jogo
    oled.setFont(u8g2_font_6x12_tr);
    oled.drawStr(37, 13, "KITTY RUN");

    oled.setFont(u8g2_font_5x8_tr);
    oled.drawStr(49, 22, "DELUXE");

    // Gatinho do jogo
    sprite_gatinho(-4, false);

    // Instrução para iniciar
    oled.setFont(u8g2_font_5x8_tr);
    oled.drawStr(20, 61, "PRESS JOYSTICK");

  } while (oled.nextPage());
}


// CARREGAMENTO DO RECORDE
void carregarRecorde() {

  // Verifica se o espaço da EEPROM já foi inicializado
  if (EEPROM.read(ENDERECO_MARCADOR) == MARCADOR_RECORDE) {

    // Recupera o recorde salvo anteriormente
    EEPROM.get(ENDERECO_RECORDE, recordePeixes);

  } else {

    // Primeira inicialização do sistema de recorde
    recordePeixes = 0;

    // Salva o valor inicial
    EEPROM.put(ENDERECO_RECORDE, recordePeixes);

    // Registra que a EEPROM foi inicializada
    EEPROM.update(ENDERECO_MARCADOR, MARCADOR_RECORDE);
  }
}



// ATUALIZAÇÃO DO RECORDE
void atualizarRecorde() {

  // Só atualiza quando a pontuação superar o recorde
  if (peixesColetados > recordePeixes) {

    recordePeixes = peixesColetados;

    // Salva o novo recorde na memória permanente
    EEPROM.put(ENDERECO_RECORDE, recordePeixes);
  }
}


// ATUALIZAÇÃO DA DIFICULDADE PROGRESSIVA
void atualizarDificuldade(unsigned long agora) {
  // Calcula o tempo de sobrevivência do jogador
  unsigned long tempoDecorrido = agora - inicioPartida;

  // Determina o nível de dificuldade com base no tempo
  unsigned long nivelCalculado = (tempoDecorrido / INTERVALO_DIFICULDADE) + 1;

  // Impede que a dificuldade ultrapasse o nível máximo
  if (nivelCalculado > NIVEL_MAXIMO) {
    nivelCalculado = NIVEL_MAXIMO;
  }

  // Atualiza as velocidades somente quando o nível mudar
  if (nivelCalculado != nivelDificuldade) {
    nivelDificuldade = (int)nivelCalculado;
    VELOCIDADE_CAIXA = 2 + (nivelDificuldade - 1); // Aumenta a velocidade das caixas
    VELOCIDADE_PEIXE = 2 + (nivelDificuldade - 1); // Aumenta a velocidade dos peixinhos
    VELOCIDADE_CHAO = 3 + (nivelDificuldade - 1); // Aumenta a velocidade do chão
  }
}



// SPRITE DO GATINHO
void sprite_gatinho(int deslocamentoY, bool correndo) {

  // Recorte vertical:
  // Só envia à U8g2 figuras inteiramente visíveis.
  // O gatinho pode continuar seu salto fora da tela.

  //RABINHO
  if (35 + deslocamentoY >= 0) {

    oled.drawLine(37, 49 + deslocamentoY, 31, 45 + deslocamentoY);

    oled.drawLine(31, 45 + deslocamentoY, 30, 38 + deslocamentoY);

    oled.drawLine(30, 38 + deslocamentoY, 33, 35 + deslocamentoY);
  }

  // CORPINHO
  // Mantém o contorno arredondado original.
  // Só desenha diretamente quando está totalmente visível.
  if (43 + deslocamentoY >= 0 &&
      54 + deslocamentoY < 64) {

    oled.drawRFrame(36, 43 + deslocamentoY, 21, 12, 4);
  }

  // QUATRO PATINHAS
  if (pulando) {
    // Durante o salto:
    if (53 + deslocamentoY >= 0 &&
        58 + deslocamentoY < 64) {

      oled.drawBox(38, 53 + deslocamentoY, 3, 6);
      oled.drawBox(43, 53 + deslocamentoY, 3, 6);
      oled.drawBox(50, 53 + deslocamentoY, 3, 6);
      oled.drawBox(55, 53 + deslocamentoY, 3, 6);
    }

  } else if (correndo) { //Animação das patinhas correndo

    // Quadro A da corrida
    oled.drawLine(39, 53, 37, 58);
    oled.drawLine(44, 53, 46, 58);
    oled.drawLine(51, 53, 49, 58);
    oled.drawLine(56, 53, 58, 58);

  } else {

    // Quadro B da corrida
    oled.drawLine(39, 53, 41, 58);
    oled.drawLine(44, 53, 42, 58);
    oled.drawLine(51, 53, 53, 58);
    oled.drawLine(56, 53, 54, 58);
  }

  // ORELHINHAS
  if (22 + deslocamentoY >= 0) {

    oled.drawTriangle(
      43, 31 + deslocamentoY,
      43, 22 + deslocamentoY,
      49, 28 + deslocamentoY
    );

    oled.drawTriangle(
      51, 28 + deslocamentoY,
      57, 22 + deslocamentoY,
      57, 31 + deslocamentoY
    );
  }

  // CABECINHA
  if (27 + deslocamentoY >= 0) {
    oled.drawCircle(50, 35 + deslocamentoY, 8);
  }

  // OLHINHOS
  if (32 + deslocamentoY >= 0) {

    oled.drawDisc(47, 33 + deslocamentoY, 1);
    oled.drawDisc(53, 33 + deslocamentoY, 1);
  }

  // NARIZINHO
  if (37 + deslocamentoY >= 0) {
    oled.drawBox(49, 37 + deslocamentoY, 3, 2);
  }

  // BOQUINHA
  if (39 + deslocamentoY >= 0) {

    oled.drawLine(
      50, 39 + deslocamentoY,
      50, 40 + deslocamentoY
    );
  }

  if (41 + deslocamentoY >= 0) {

    oled.drawPixel(48, 41 + deslocamentoY);
    oled.drawPixel(49, 42 + deslocamentoY);
    oled.drawPixel(51, 42 + deslocamentoY);
    oled.drawPixel(52, 41 + deslocamentoY);
  }

  // BIGODINHOS
  if (37 + deslocamentoY >= 0) {

    oled.drawLine(
      45, 38 + deslocamentoY,
      41, 37 + deslocamentoY
    );

    oled.drawLine(
      45, 40 + deslocamentoY,
      41, 41 + deslocamentoY
    );

    oled.drawLine(55, 38 + deslocamentoY, 59, 37 + deslocamentoY);

    oled.drawLine(55, 40 + deslocamentoY,59, 41 + deslocamentoY);
  }
}



// SPRITE DO PEIXINHO

// SPRITE DO PEIXINHO
void sprite_peixinho(int x, int y) {

  // O peixinho só é desenhado quando está
  // completamente dentro dos limites horizontais do OLED.
  // Evita coordenadas negativas nas funções gráficas.

  if (x - 12 < 0 || x + 5 >= 128) {
    return;
  }

  // Corpinho circular
  oled.drawCircle(x, y, 5);

  // Olhinho preenchido
  oled.drawDisc(x + 2, y - 1, 1);

  // Caudinha triangular
  oled.drawLine(x - 5, y, x - 12, y - 5);
  oled.drawLine(x - 12, y - 5, x - 12, y + 5);
  oled.drawLine(x - 12, y + 5, x - 5, y);
}


// SPRITE DA CAIXA PEQUENA
void sprite_caixa_pequena(int x) {

  int y = CHAO_Y - CAIXA_ALTURA + 1;

  // Não desenha se a caixa estiver completamente fora da tela
  if (x >= 128 || x + CAIXA_LARGURA <= 0) {
    return;
  }

  // Desenha a caixa pixel por pixel,
  // apenas dentro dos limites do OLED
  for (int i = 0; i < CAIXA_LARGURA; i++) {

    int px = x + i;

    // Ignora pixels fora da tela
    if (px < 0 || px >= 128) {
      continue;
    }

    for (int j = 0; j < CAIXA_ALTURA; j++) {

      int py = y + j;

      if (py < 0 || py >= 64) {
        continue;
      }

      bool borda =
        (i == 0 || i == CAIXA_LARGURA - 1 ||
         j == 0 || j == CAIXA_ALTURA - 1);

      bool diagonal1 = (i == j);

      bool diagonal2 =
        (i + j == CAIXA_LARGURA - 1);

      if (borda || diagonal1 || diagonal2) {
        oled.drawPixel(px, py);
      }
    }
  }
}




// SPRITE DA CAIXA GRANDE
void sprite_caixa_grande(int x) {

  int y = CHAO_Y - CAIXA_GRANDE_ALTURA + 1;

  // Não desenha se a caixa estiver completamente fora da tela
  if (x >= 128 || x + CAIXA_GRANDE_LARGURA <= 0) {
    return;
  }

  // Caixa totalmente dentro da tela
  if (x >= 0) {

    // Contorno
    oled.drawFrame(
      x, y,
      CAIXA_GRANDE_LARGURA,
      CAIXA_GRANDE_ALTURA
    );

    // Diagonal principal
    oled.drawLine(
      x, y,
      x + CAIXA_GRANDE_LARGURA - 1,
      y + CAIXA_GRANDE_ALTURA - 1
    );

    // Diagonal secundária
    oled.drawLine(
      x + CAIXA_GRANDE_LARGURA - 1, y,
      x, y + CAIXA_GRANDE_ALTURA - 1
    );

  } else {

    // Caixa parcialmente fora da tela pela esquerda
    // Percorre apenas as colunas que ainda estão visíveis
    int primeiraColunaVisivel = -x;

    for (int i = primeiraColunaVisivel; i < CAIXA_GRANDE_LARGURA; i++) {

      int px = x + i;

      // Desenha a borda superior e inferior
      oled.drawPixel(px, y);
      oled.drawPixel(px, y + CAIXA_GRANDE_ALTURA - 1);

      // Desenha a borda direita
      if (i == CAIXA_GRANDE_LARGURA - 1) {
        oled.drawVLine(px, y, CAIXA_GRANDE_ALTURA);
      }

      // Calcula as posições das diagonais
      int diagonal1 =
        (i * (CAIXA_GRANDE_ALTURA - 1)) /
        (CAIXA_GRANDE_LARGURA - 1);

      int diagonal2 =
        (CAIXA_GRANDE_ALTURA - 1) - diagonal1;

      // Desenha os pixels das diagonais
      oled.drawPixel(px, y + diagonal1);
      oled.drawPixel(px, y + diagonal2);
    }
  }
}


//Função para criar o chão
void desenharChao() {

  // Linha horizontal principal
  oled.drawHLine(0, CHAO_Y + 1, 128);

  // Traços móveis do chão
  for (int x = 0; x < 128; x++) {

    // Calcula a posição no padrão
    int posicao =
      (x + deslocamentoChao) % ESPACAMENTO_CHAO;

    // Desenha apenas os 7 primeiros pixels
    // de cada intervalo de 16 pixels
    if (posicao < 7) {

      oled.drawPixel(x, CHAO_Y + 4);
    }
  }
}



// DETECÇÃO DE COLISÃO
// Verifica a sobreposição entre o gatinho e a caixa atual.
bool verificarColisao() {

  if (!caixaAtiva) {
    return false;
  }

  // Coordenadas da área de colisão do gatinho
  int gatoEsquerda = GATO_X;
  int gatoDireita = GATO_X + GATO_LARGURA;

  int gatoTopo = GATO_Y + deslocamentoY;
  int gatoBase = gatoTopo + GATO_ALTURA;

  // Determina o tamanho do obstáculo atual
  int larguraAtual;
  int alturaAtual;

  if (caixaGrandeAtiva) {
    larguraAtual = CAIXA_GRANDE_LARGURA;
    alturaAtual = CAIXA_GRANDE_ALTURA;
  } else {
    larguraAtual = CAIXA_LARGURA;
    alturaAtual = CAIXA_ALTURA;
  }

  // Coordenadas da caixa atual
  int caixaEsquerda = caixaX;
  int caixaDireita = caixaX + larguraAtual;

  int caixaTopo = CHAO_Y - alturaAtual + 1;
  int caixaBase = caixaTopo + alturaAtual;

  // Verifica sobreposição horizontal
  bool colisaoHorizontal =
    (gatoEsquerda < caixaDireita) &&
    (gatoDireita > caixaEsquerda);

  // Verifica sobreposição vertical
  bool colisaoVertical =
    (gatoTopo < caixaBase) &&
    (gatoBase > caixaTopo);

  return colisaoHorizontal && colisaoVertical;
}



// TELA DE GAME OVER
void desenharGameOver() {

  // Moldura da tela
  oled.drawFrame(0, 0, 128, 64);

  // Título principal
  oled.setFont(u8g2_font_7x14B_tr);
  oled.drawStr(28, 19, "GAME OVER");

  // Linha divisória
  oled.drawHLine(12, 25, 104);

  
  // PONTUAÇÃO DA PARTIDA E RECORDE
  oled.setFont(u8g2_font_5x8_tr);

  // Quantidade de peixinhos coletados nesta partida
  oled.setCursor(12, 36);
  oled.print("FISH: ");
  oled.print(peixesColetados);

  // Maior pontuação registrada na EEPROM
  oled.setCursor(12, 46);
  oled.print("BEST: ");
  oled.print(recordePeixes);

  // Instrução para reiniciar
  oled.drawStr(12, 58, "APERTE JOYSTICK");


  //Gatinho triste 
  oled.drawCircle(110, 15, 7); //Cabecinha

  //Orelhinhas
  oled.drawTriangle(104, 11, 104, 4, 109, 8); 
  oled.drawTriangle(111, 8, 116, 4, 116, 11);

  // Olhinho esquerdo fechado
  oled.drawLine(106, 14, 109, 14);

  // Olhinho direito fechado
  oled.drawLine(112, 14, 115, 14);

  // Narizinho
  oled.drawPixel(110, 17);

  // Boquinha triste
  oled.drawPixel(108, 20);
  oled.drawPixel(109, 19);
  oled.drawPixel(110, 19);
  oled.drawPixel(111, 19);
  oled.drawPixel(112, 20);

  // Bigodinhos
  oled.drawLine(104, 17, 101, 16);
  oled.drawLine(104, 19, 101, 20);
  oled.drawLine(116, 17, 119, 16);
  oled.drawLine(116, 19, 119, 20);
}


// INICIAR GAME OVER
void iniciarGameOver() {

  gameOver = true;

  // Verifica se a partida estabeleceu um novo recorde
  atualizarRecorde();

  // Interrompe o som anterior, caso exista
  noTone(PIN_BUZZER);

  // Som de derrota: três notas descendentes
  tone(PIN_BUZZER, 600, 150);
  delay(170);
  tone(PIN_BUZZER, 450, 150);
  delay(170);
  tone(PIN_BUZZER, 300, 300);

  // Desenha a tela de derrota
  oled.firstPage();

  do {
    desenharGameOver();
  } while (oled.nextPage());
}


// REINICIAR PARTIDA
void reiniciarJogo() {

  // Retorna o gatinho ao chão
  deslocamentoY = 0;
  velocidadeY = 0;

  pulando = false;
  joystickLiberado = false; // Exige soltar o joystick antes de outro salto
  quadroCorrida = false; // Reinicia a animação da corrida
  deslocamentoChao = 0; // Reinicia o chão
  peixesColetados = 0; // Reinicia o contador de peixinhos
  nivelDificuldade = 1; // Reinicia a dificuldade para o nível inicial

  // Restaura as velocidades originais
  VELOCIDADE_CAIXA = 2;
  VELOCIDADE_PEIXE = 2;
  VELOCIDADE_CHAO = 3;  

  posicionarObjetosIniciais(); // Sorteia os objetos da nova partida

  unsigned long agora = millis(); // Reinicia os temporizadores

  ultimaFisicaPulo = agora;
  ultimoFrame = agora;
  ultimaAnimacao = agora;

  inicioPartida = agora; // Reinicia a contagem do tempo de sobrevivência

  gameOver = false; // Retorna ao estado de partida em andamento
}



// REPOSICIONAMENTO DO PEIXINHO
void reposicionarPeixe() {

  // Sorteia uma nova posição horizontal
  peixeX = random(
    DISTANCIA_MINIMA_PEIXE,
    DISTANCIA_MAXIMA_PEIXE + 1
  );

  // Sorteia uma das três alturas possíveis
  int alturaSorteada = random(0, 3);

  if (alturaSorteada == 0) {
    peixeY = 44;
  } else if (alturaSorteada == 1) {
    peixeY = 34;
  } else {
    peixeY = 24;
  }

  peixeAtivo = true;
}


// DETECÇÃO DE COLETA DO PEIXINHO
bool verificarColetaPeixe() {

  if (!peixeAtivo) {
    return false;
  }

  // Área de colisão do gatinho
  int gatoEsquerda = GATO_X;
  int gatoDireita = GATO_X + GATO_LARGURA;

  int gatoTopo = GATO_Y + deslocamentoY;
  int gatoBase = gatoTopo + GATO_ALTURA;

  // Área de coleta do peixinho
  // Considera o corpinho circular e a cauda
  int peixeEsquerda = peixeX - 12;
  int peixeDireita = peixeX + 5;

  int peixeTopo = peixeY - 5;
  int peixeBase = peixeY + 5;

  // Verifica sobreposição horizontal
  bool colisaoHorizontal =
    (gatoEsquerda < peixeDireita) &&
    (gatoDireita > peixeEsquerda);

  // Verifica sobreposição vertical
  bool colisaoVertical =
    (gatoTopo < peixeBase) &&
    (gatoBase > peixeTopo);

  return colisaoHorizontal && colisaoVertical;
}


// LEITURA DO BOTÃO DO JOYSTICK
// Detecta um novo pressionamento com debounce.
bool botaoFoiPressionado(unsigned long agora) {

  bool leitura = digitalRead(PIN_JOYSTICK_SW);

  // Detecta mudança na leitura elétrica
  if (leitura != ultimaLeituraBotao) {
    ultimaMudancaBotao = agora;
  }

  // Aceita a mudança após estabilização
  if (agora - ultimaMudancaBotao >= DEBOUNCE_BOTAO) {

    if (leitura != estadoEstavelBotao) {

      estadoEstavelBotao = leitura;

      // LOW significa botão pressionado
      if (estadoEstavelBotao == LOW && botaoLiberado) {

        botaoLiberado = false;
        ultimaLeituraBotao = leitura;

        return true;
      }

      // Rearma somente quando o botão é solto
      if (estadoEstavelBotao == HIGH) {
        botaoLiberado = true;
      }
    }
  }

  ultimaLeituraBotao = leitura;

  return false;
}



// POSICIONAMENTO INICIAL DOS OBJETOS
void posicionarObjetosIniciais() {
  caixaGrandeAtiva = (random(0, 2) == 1); // Sorteia se a primeira caixa será pequena ou grande
  caixaX = random(DISTANCIA_MINIMA, DISTANCIA_MAXIMA + 1); // Sorteia a posição inicial da caixa
  caixaAtiva = true;

  // Sorteia a altura do peixinho
  int alturaSorteada = random(0, 3);

  if (alturaSorteada == 0) {
    peixeY = 44;
  } else if (alturaSorteada == 1) {
    peixeY = 34;
  } else {
    peixeY = 24;
  }

  // Sorteia a posição inicial do peixinho
  // Mantém uma distância horizontal mínima da caixa
  const int DISTANCIA_INICIAL = 80;

  do {
    peixeX = random(150, 321);
  } while (
    abs(peixeX - caixaX) < DISTANCIA_INICIAL
  );

  peixeAtivo = true;
}


// LOOP PRINCIPAL
void loop() {

  unsigned long agora = millis();

  // Verifica o botão do joystick
  bool botaoPressionado = botaoFoiPressionado(agora);

   // A. CONTROLE DO MENU INICIAL
    if (menuInicial) { // Inicia o jogo quando o jogador aperta o botão SW
      
      if (botaoPressionado) {
        menuInicial = false;

        // Inicializa os temporizadores da partida
        ultimoFrame = agora;
        ultimaAnimacao = agora;
        ultimaFisicaPulo = agora;

        inicioPartida = agora; // Inicia a contagem do tempo de sobrevivência
      }
      return; // Não executa a lógica do jogo enquanto estiver no menu
    }

  // B. CONTROLE DO GAME OVER
  if (gameOver) {

    // Reinicia quando o jogador aperta o botão SW
    if (botaoPressionado) {
      reiniciarJogo();
    }

    // Enquanto estiver em Game Over,
    // não atualiza a física nem o cenário.
    return;
  }

  // C. LEITURA DO JOYSTICK
  int leituraY = analogRead(PIN_JOYSTICK_Y);

  // Detecta alavanca para cima
  bool joystickParaCima =
    (leituraY < LIMIAR_PULO);

  // Detecta alavanca para baixo
  bool joystickParaBaixo =
    (leituraY > LIMIAR_PULO_ALTO);

  // D. CONTROLE DOS SALTOS
  // Rearma o controle quando a alavanca volta à posição neutra
  if (!joystickParaCima && !joystickParaBaixo) {
    joystickLiberado = true;
  }

  // Só permite iniciar um salto quando o gatinho estiver no chão
  if (!pulando && joystickLiberado) {

    if (joystickParaCima) {
      // Salto normal
      velocidadeY = FORCA_PULO;
      pulando = true;
      joystickLiberado = false;
      ultimaFisicaPulo = agora;
      tone(PIN_BUZZER, 900, 100);

    } else if (joystickParaBaixo) {
      // Salto alto
      velocidadeY = FORCA_PULO_ALTO;
      pulando = true;
      joystickLiberado = false;
      ultimaFisicaPulo = agora;
      tone(PIN_BUZZER, 1100, 120); // Som um pouco mais agudo para o salto alto
    }
  }

  // E. ANIMAÇÃO DA CORRIDA
  if (!pulando && agora - ultimaAnimacao >= INTERVALO_CORRIDA) {
      ultimaAnimacao = agora;
      quadroCorrida = !quadroCorrida; // Alterna os quadros das patinhas
  }

  // F. ATUALIZAÇÃO DA FÍSICA
  // A física do salto é independente dos frames do cenário.
  if (pulando && agora - ultimaFisicaPulo >= INTERVALO_FISICA_PULO) {
    ultimaFisicaPulo = agora;
    deslocamentoY += velocidadeY; // Atualiza a posição vertical
    velocidadeY += GRAVIDADE; // Aplica a gravidade
    // Detecta o retorno ao chão
    if (deslocamentoY >= 0) {
      deslocamentoY = 0;
      velocidadeY = 0;
      pulando = false;
      ultimaAnimacao = agora; // Reinicia o tempo da animação
    }
  }

  // G. ATUALIZAÇÃO DA DIFICULDADE PROGRESSIVA
  atualizarDificuldade(agora);


  // H. ATUALIZAÇÃO DO CENÁRIO
  if (agora - ultimoFrame >= INTERVALO_FRAME) {

    ultimoFrame = agora;

  // MOVIMENTAÇÃO DOS OBSTÁCULOS
  if (caixaAtiva) {

    // Move a caixa atual para a esquerda
    caixaX -= VELOCIDADE_CAIXA;

    // Largura do obstáculo atual
    int larguraAtual;

    if (caixaGrandeAtiva) {
        larguraAtual = CAIXA_GRANDE_LARGURA;
    } else {
        larguraAtual = CAIXA_LARGURA;
    }

    // Verifica se a caixa saiu completamente da tela
    if (caixaX + larguraAtual <= 0) {

      // Sorteia o próximo tipo de caixa
      caixaGrandeAtiva = (random(0, 2) == 1);

      // Sorteia a posição de reaparecimento
      caixaX = random(DISTANCIA_MINIMA, DISTANCIA_MAXIMA + 1);
    }
  }

    // MOVIMENTAÇÃO DO PEIXINHO
    if (peixeAtivo) {

      // Move o peixinho para a esquerda
      peixeX -= VELOCIDADE_PEIXE;

      // Quando o peixinho sai completamente da tela,
      // sorteia uma nova posição e altura
      if (peixeX + 5 < 0) {
        reposicionarPeixe();
      }
  }


    // Move o chão para a esquerda
    deslocamentoChao += VELOCIDADE_CHAO;

    // Reinicia o deslocamento periodicamente e mantém o deslocamento dentro dos 16 pixels
    if (deslocamentoChao >= ESPACAMENTO_CHAO) {
      deslocamentoChao %= ESPACAMENTO_CHAO;
    }

    // I. VERIFICAÇÃO DE COLISÃO
    // Verifica a colisão depois de atualizar
    // a posição do gatinho e da caixa.
    if (verificarColisao()) {
      iniciarGameOver();
      // Interrompe esta atualização do jogo
      return;
    }


    // J. VERIFICAÇÃO DA COLETA DO PEIXINHO
    if (verificarColetaPeixe()) {

      // Acrescenta um peixinho ao contador
      peixesColetados++;

      // Reposiciona o próximo peixinho
      reposicionarPeixe();

      // Som de coleta: nota aguda e curta
      tone(PIN_BUZZER, 1400, 90);
}

    // K. DESENHO NO OLED
    oled.firstPage();

    do {

      desenharChao();

      sprite_gatinho(deslocamentoY, quadroCorrida);

      
      if (caixaAtiva) {
        if (caixaGrandeAtiva) {
          // Desenha a caixa grande
            sprite_caixa_grande(caixaX);
        } else {
          // Desenha a caixa pequena
          sprite_caixa_pequena(caixaX);
        }
    }

      if(peixeAtivo){
        sprite_peixinho(peixeX, peixeY);
      }

      //Contador de peixinhos
      oled.setFont(u8g2_font_5x8_tr);
      oled.setCursor(2, 9);
      oled.print("FISH: ");
      oled.print(peixesColetados);

    } while (oled.nextPage());
  }
}
