#pragma once

#ifndef SLIDER_H
#define SLIDER_H

#include "gl_canvas2d.h"
#include <stdio.h> 
#include "UI_component.h"
#include "Constants.h"
#include <functional>

class Slider : public UI_Component{
private:
    std::function<void(float)> onChange;

public:
    int x, y, largura, altura;
    float valor;
    bool arrastando;


    Slider(int _x, int _y, int _largura);

    void desenha() override;

    bool clicouSlider(int mouseX, int mouseY);
    void atualizar(int mouseX);

	void mouse(int button, int state, int mouseX, int mouseY) override;

    void setOnChange(std::function<void(float)> callback) {
        onChange = callback;
    }
};



#endif 