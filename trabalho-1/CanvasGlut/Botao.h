#pragma once

#ifndef BOTAO_H
#define BOTAO_H

#include "gl_canvas2d.h"
#include <stdio.h> 
#include <functional>
#include "UI_component.h"
#include "Constants.h"

class Botao : public UI_Component{
private:
    int x, y, largura, altura;
    const char* textoMostrar;
    const char* textoOcultar;

    std::function<void()> onClick;


public:
    bool ativo;
    
    Botao(int _x, int _y, int _largura, int _altura, const char* _txtMostrar, const char* _txtOcultar); // Construtor: define as propriedades iniciais do botão

    void desenha() override;
    bool colidiu(int mouseX, int mouseY); // Função ver onde foi o clique, se esta dentro do botao

    void mouse(int button, int state, int mouseX, int mouseY) override;

	void setOnClick(std::function<void()> callback) { 
        onClick = callback; 
    }

};


#endif