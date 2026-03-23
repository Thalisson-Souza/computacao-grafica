#include "Slider.h"
#include "gl_canvas2d.h" 
#include <stdio.h>       


Slider::Slider(int _x, int _y, int _largura) {
    x = _x;
    y = _y;
    largura = _largura;
    valor = VALOR_INICIAL; // começa no meio
    arrastando = false;
}

void Slider::desenharSlider() {
    CV::color(0.23f, 0.51f, 0.96f); // cor da barra do slider
    CV::rectFill(x, y, x + largura, y + ALTURA_BARRA);

    int posicaoX = x + valor * largura;

	CV::color(0.86f, 0.92f, 0.99f); // cor da bolinha do slider
    CV::circleFill(posicaoX, y + OFFSET_Y_BOTAO, RAIO_BOTAO, SEGMENTOS_CIRCULO);

    int valorPorcentagem = (int)(valor * 100.0f);

    char texto[30];
    sprintf_s(texto, "%d%%", valorPorcentagem);

	CV::color(0.86f, 0.92f, 0.99f); // cor do texto do slider
    CV::text(x + largura + 20, y, texto);
}


bool Slider::clicouSlider(int mouseX, int mouseY) {
    return (mouseX >= x && mouseX <= x + largura &&
        mouseY >= y - MARGEM_CLIQUE_Y && mouseY <= y + MARGEM_CLIQUE_Y);
}

void Slider::atualizar(int mouseX) {
    valor = (mouseX - x) / (float)largura;

    // (limitar entre 0 e 1)
    if (valor < 0) valor = 0;
    if (valor > 1) valor = 1;
}

void Slider::mouse(int button, int state, int mouseX, int mouseY) {
    if (state == 0) {
        if (clicouSlider(mouseX, mouseY)) {
            arrastando = true;
        }
    }
    
    if (state == 1) { // soltou
        arrastando = false;
    }

    if (arrastando) { // se esta movimentando
        atualizar(mouseX);
    }
}