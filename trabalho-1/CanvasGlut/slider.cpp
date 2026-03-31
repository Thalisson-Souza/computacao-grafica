#include "Slider.h"
#include "gl_canvas2d.h" 
#include <stdio.h>       


Slider::Slider(int _x, int _y, int _largura) {
    x = _x;
    y = _y;
    largura = _largura;
    valor = SliderPadrao::VALOR_INICIAL; // começa no meio
    arrastando = false;
}

void Slider::desenha() {
    CV::color(Cores::BOTAO_R, Cores::BOTAO_G, Cores::BOTAO_B); // cor da barra do slider
    CV::rectFill(x, y, x + largura, y + SliderPadrao::ALTURA_BARRA);

    int posicaoX = x + valor * largura;

    CV::color(Cores::BORDA_R, Cores::BORDA_G, Cores::BORDA_B); // cor da bolinha do slider
    CV::circleFill(posicaoX, y + SliderPadrao::OFFSET_Y_BOTAO, SliderPadrao::RAIO_BOTAO, SliderPadrao::SEGMENTOS_CIRCULO);

    int valorPorcentagem = (int)(valor * SliderPadrao::PERCENTUAL_MAXIMO);

    char texto[30];
    sprintf_s(texto, "%d%%", valorPorcentagem);

    CV::color(Cores::BORDA_R, Cores::BORDA_G, Cores::BORDA_B); // cor do texto do slider
    CV::text(x + largura + SliderPadrao::OFFSET_X_TEXTO, y, texto);
}


bool Slider::clicouSlider(int mouseX, int mouseY) {
    return (mouseX >= x && mouseX <= x + largura &&
        mouseY >= y - SliderPadrao::MARGEM_CLIQUE_Y && mouseY <= y + SliderPadrao::MARGEM_CLIQUE_Y);
}

void Slider::atualizar(int mouseX) {
    valor = (mouseX - x) / (float)largura;

    // (limitar entre 0 e 1)
    if (valor < 0) valor = 0;
    if (valor > 1) valor = 1;

    if (onChange) onChange(valor);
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