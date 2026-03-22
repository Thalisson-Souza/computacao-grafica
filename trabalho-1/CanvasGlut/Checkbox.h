#pragma once

#ifndef CHECKBOX_H
#define CHECKBOX_H

class Checkbox {
public:
    int x, y, tamanho;
    bool marcado;
    const char* texto;

    Checkbox(int _x, int _y, const char* _texto);

    void desenharCheckbox();
    bool colidiu(int mouseX, int mouseY);
    void mouse(int button, int state, int mouseX, int mouseY);
};

#endif