#pragma once

#ifndef BOTAO_H
#define BOTAO_H

#include "gl_canvas2d.h"
#include <stdio.h> 

class Botao {
public:
    int x, y, largura, altura;
    const char* textoMostrar;
    const char* textoOcultar;
    bool ativo;

    Botao(int _x, int _y, int _largura, int _altura, const char* _txtMostrar, const char* _txtOcultar); // Construtor: define as propriedades iniciais do botão
    void desenhaBotao(); // Função desenhar o botão
    bool colidiu(int mouseX, int mouseY); // Função ver onde foi o clique, se esta dentro do botao

    void mouse(int button, int state, int mouseX, int mouseY);
};


#endif