#pragma once

#ifndef CONSTANTS_H
#define CONSTANTS_H

namespace Janela {
    constexpr int LARGURA_TELA = 1000;
    constexpr int ALTURA_TELA = 750;
}

namespace Painel {
	constexpr int LARGURA = Janela::LARGURA_TELA;
    constexpr int ALTURA = 50;
    constexpr int POSICAO_Y = 600;
}

namespace Cena {
    constexpr int LIMITE_ESQUERDA = 0;
    constexpr int LIMITE_DIREITA = Janela::LARGURA_TELA;
    constexpr int LIMITE_BAIXO = 50;
    constexpr int LIMITE_CIMA = Painel::POSICAO_Y;
}

namespace ImagemPadrao {
    constexpr float POSICAO_INICIAL_X = 200.0f;
    constexpr float POSICAO_INICIAL_Y = 200.0f;
}

namespace BotaoImagem {
    constexpr int X = 15;
    constexpr int Y = 635;
    constexpr int LARGURA = 180;
    constexpr int ALTURA = 50;
}

namespace BotaoRetangulo {
    constexpr int X = 220;
    constexpr int Y = 635;
    constexpr int LARGURA = 270;
    constexpr int ALTURA = 50;
}

namespace SliderPadrao {
    constexpr int X = 720;
    constexpr int Y = 650;
    constexpr int LARGURA = 210;

    constexpr int ALTURA_BARRA = 10;
    constexpr int OFFSET_Y_BOTAO = 6;
    constexpr int RAIO_BOTAO = 12;
    constexpr int SEGMENTOS_CIRCULO = 24;
    constexpr int OFFSET_X_TEXTO = 20;
    constexpr int MARGEM_CLIQUE_Y = 10;
    constexpr float VALOR_INICIAL = 0.5f;
    constexpr float VALOR_MINIMO = 0.0f;
    constexpr float VALOR_MAXIMO = 1.0f;
    constexpr float PERCENTUAL_MAXIMO = 100.0f;
}

namespace CheckboxPadrao {
    constexpr int X = 650;
    constexpr int Y = 635;
    constexpr int TAMANHO = 40;
    constexpr int PREENCHIMENTO = 3;
}

namespace Texto {
    constexpr int DESLOCAMENTO_X_BOTAO = 20;
    constexpr int DESLOCAMENTO_Y_BOTAO = 20;
    constexpr int DESLOCAMENTO_X_CHECKBOX = -50;
    constexpr int DESLOCAMENTO_Y_CHECKBOX = 50;
}

namespace Cores {
    constexpr float FUNDO_R = 0.055f;
    constexpr float FUNDO_G = 0.070f;
    constexpr float FUNDO_B = 0.120f;

    constexpr float FUNDO_CONTROLES_R = 0.110f;
    constexpr float FUNDO_CONTROLES_G = 0.120f;
    constexpr float FUNDO_CONTROLES_B = 0.180f;

    constexpr float BOTAO_R = 0.200f;
    constexpr float BOTAO_G = 0.220f;
    constexpr float BOTAO_B = 0.320f;

    constexpr float BORDA_R = 0.180f;
    constexpr float BORDA_G = 0.850f;
    constexpr float BORDA_B = 0.680f;

    constexpr float RETANGULO_DESENHANDO_R = 0.180f;
    constexpr float RETANGULO_DESENHANDO_G = 0.850f;
    constexpr float RETANGULO_DESENHANDO_B = 0.680f;
}

#endif