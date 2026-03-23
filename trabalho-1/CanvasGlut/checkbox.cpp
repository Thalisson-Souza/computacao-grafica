#include "Checkbox.h"
#include "gl_canvas2d.h"
#include <stdio.h>

// Construtor
Checkbox::Checkbox(int _x, int _y, const char* _texto) {
    x = _x;
    y = _y;
    tamanho = 40; 
    texto = _texto;
    marcado = false; 
}

void Checkbox::desenharCheckbox() {
    CV::color(0.23f, 0.51f, 0.96f); // Cor da borda
    CV::rect(x, y, x + tamanho, y + tamanho);

    if (marcado) { // se tiver marcado desenha o check.
        CV::color(0.86f, 0.92f, 0.99f); // cor a ser pintado
        CV::rectFill(x + 3, y + 3, x + tamanho - 3, y + tamanho - 3);
    }

    // escreve ao lado do checkbox
    CV::color(0.86f, 0.92f, 0.99f); // cor do texto 
    CV::text(x - 10, y + 50, texto);
}

bool Checkbox::colidiu(int mouseX, int mouseY) {
    return (mouseX >= x && mouseX <= x + tamanho &&
        mouseY >= y && mouseY <= y + tamanho);
}

void Checkbox::mouse(int button, int state, int mouseX, int mouseY) {
    if (state == 0) { 
        if (colidiu(mouseX, mouseY)) {
            marcado = !marcado; 
        }
    }
}