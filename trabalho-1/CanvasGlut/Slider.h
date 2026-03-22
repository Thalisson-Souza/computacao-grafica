#pragma once

#ifndef SLIDER_H
#define SLIDER_H

#include "gl_canvas2d.h"
#include <stdio.h> 


class Slider {
private:
    int ALTURA_BARRA = 5;

    // configurações do botao circulo
    int OFFSET_Y_BOTAO = 2;
    int RAIO_BOTAO = 8;
    int SEGMENTOS_CIRCULO = 20;

    // configurações texto
    int OFFSET_Y_TEXTO = 20;
    int TAMANHO_BUFFER_TEXTO = 30;

    // configurações de interação
    int MARGEM_CLIQUE_Y = 10;
    float VALOR_INICIAL = 0.5f;


public:
    int x, y, largura, altura;
    float valor;
    bool arrastando;

    Slider(int _x, int _y, int _largura);
    void desenharSlider();
    bool clicouSlider(int mouseX, int mouseY);
    void atualizar(int mouseX);

	void mouse(int button, int state, int mouseX, int mouseY);
};



#endif 