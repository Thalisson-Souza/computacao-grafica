#pragma once

#ifndef CHECKBOX_H
#define CHECKBOX_H

#include "UI_component.h"
#include "Constants.h"
#include <functional>

class Checkbox : public UI_Component{
private:
    std::function<void(bool)> onChange;

public:
    int x, y, tamanho;
    bool marcado;
    const char* texto;

    Checkbox(int _x, int _y, const char* _texto);

    void desenha() override;

    bool colidiu(int mouseX, int mouseY);
    void mouse(int button, int state, int mouseX, int mouseY) override;

    void setOnChange(std::function<void(bool)> callback) {
        onChange = callback;
    }
};

#endif