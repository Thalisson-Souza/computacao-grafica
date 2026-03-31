#include "Botao.h"
#include "gl_canvas2d.h" 
#include <stdio.h>    


Botao::Botao(int _x, int _y, int _largura, int _altura, const char* _txtMostrar, const char* _txtOcultar) {
    x = _x;
    y = _y;
    largura = _largura;
    altura = _altura;
    textoMostrar = _txtMostrar;
    textoOcultar = _txtOcultar;
    ativo = false;
}

void Botao::desenha() {
    CV::color(Cores::BOTAO_R, Cores::BOTAO_G, Cores::BOTAO_B); // cor do fundo
    CV::rectFill(x, y, x + largura, y + altura); // fundo

    CV::color(Cores::BORDA_R, Cores::BORDA_G, Cores::BORDA_B); // cor do contorno
    CV::rect(x, y, x + largura, y + altura);   // contorno

    // define qual texto
    int textoX = x + Texto::DESLOCAMENTO_X_BOTAO;   
    int textoY = y + Texto::DESLOCAMENTO_Y_BOTAO;
    if (ativo) {
        CV::text(textoX, textoY, textoOcultar);
    }
    else {
        CV::text(textoX, textoY, textoMostrar);
    }
}

// função ver onde foi o clique, se esta dentro do botao
bool Botao::colidiu(int mouseX, int mouseY) {
    return (mouseX >= x && mouseX <= x + largura && mouseY >= y && mouseY <= y + altura);
}

void Botao::mouse(int button, int state, int mouseX, int mouseY) {
    if (button == 0 && state == 0) { 
        if (colidiu(mouseX, mouseY)) {
            ativo = !ativo; 

            if(onClick){
                onClick();
            }
        }
    }
}