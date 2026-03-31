#include "Checkbox.h"
#include "gl_canvas2d.h"
#include <stdio.h>

// Construtor
Checkbox::Checkbox(int _x, int _y, const char* _texto) {
    x = _x;
    y = _y;
    tamanho = CheckboxPadrao::TAMANHO; 
    texto = _texto;
    marcado = false; 
}

void Checkbox::desenha() {
    CV::color(Cores::BOTAO_R, Cores::BOTAO_G, Cores::BOTAO_B); // Cor da borda
    CV::rect(x, y, x + tamanho, y + tamanho);

    if (marcado) { // se tiver marcado desenha o check.
        CV::color(Cores::BORDA_R, Cores::BORDA_G, Cores::BORDA_B); // cor a ser pintado
        CV::rectFill(x + CheckboxPadrao::PREENCHIMENTO, y + CheckboxPadrao::PREENCHIMENTO, x + tamanho -CheckboxPadrao::PREENCHIMENTO, y + tamanho - CheckboxPadrao::PREENCHIMENTO);
    }

    // escreve ao lado do checkbox
    CV::color(Cores::BORDA_R, Cores::BORDA_G, Cores::BORDA_B); // cor do texto 
    CV::text(x + Texto::DESLOCAMENTO_X_CHECKBOX, y + Texto::DESLOCAMENTO_Y_CHECKBOX, texto);
}

bool Checkbox::colidiu(int mouseX, int mouseY) {
    return (mouseX >= x && mouseX <= x + tamanho &&
        mouseY >= y && mouseY <= y + tamanho);
}

void Checkbox::mouse(int button, int state, int mouseX, int mouseY) {
    if (state == 0) { 
        if (colidiu(mouseX, mouseY)) {
            marcado = !marcado; 
            if (onChange) onChange(marcado);
        }
    }
}