#pragma once

#ifndef IMAGE_SCENE_H
#define IMAGE_SCENE_H

#include "Drawable.h"
#include "Bmp.h"
#include "gl_canvas2d.h"

class Image_scene : public Drawable {
private:
    Bmp* imagem;
    float posImagemX, posImagemY;
    bool arrastando;
    float arrastoX, arrastoY;
    bool ativo;

    // limites de tela 
    int limiteTelaDir = 1000;
    int limiteTelaEsq = 0;
    int limiteTelaBaixo = 150;
    int limiteTelaCima = 600;

public:
    Image_scene(const char* caminho, float startX, float startY);

    // mwtodos da interface
    void render() override;
    void mouse(int button, int state, int mouseX, int mouseY) override;
    bool isInside(int mx, int my) override;

    void setAtivo(bool estado) { ativo = estado; }
};

#endif