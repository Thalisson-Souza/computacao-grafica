#pragma once

#ifndef SLIDER_H
#define SLIDER_H

#include "gl_canvas2d.h"
#include <stdio.h> 
#include "UI_component.h"

class Slider : public UI_Component{
public:
    int x, y, largura, altura;
    float valor;
    bool arrastando;

    // variaveis de configs de estilo/tamanho do slider
    int ALTURA_BARRA = 10;
    // configurações do botao circulo
    int OFFSET_Y_BOTAO = 6;    
	int RAIO_BOTAO = 12;       
    int SEGMENTOS_CIRCULO = 24;  
    // configurações texto
    int OFFSET_Y_TEXTO = 25;
    int TAMANHO_BUFFER_TEXTO = 30;
    // configurações de interação
    int MARGEM_CLIQUE_Y = 10;
    float VALOR_INICIAL = 0.5f;


    Slider(int _x, int _y, int _largura);

    void desenha() override;

    bool clicouSlider(int mouseX, int mouseY);
    void atualizar(int mouseX);

	void mouse(int button, int state, int mouseX, int mouseY) override;
};



#endif 