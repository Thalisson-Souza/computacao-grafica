#pragma once

#ifndef IMAGE_SCENE_H
#define IMAGE_SCENE_H

#include "Drawable.h"
#include "Bmp.h"
#include "gl_canvas2d.h"
#include "Constants.h"

class Image_scene : public Drawable {
private:
    Bmp* imagem;
    float posImagemX, posImagemY;

    // limites de tela 
    int limiteTelaDir = Cena::LIMITE_DIREITA;
    int limiteTelaEsq = Cena::LIMITE_ESQUERDA;
    int limiteTelaBaixo = Cena::LIMITE_BAIXO;
    int limiteTelaCima = Cena::LIMITE_CIMA;

    float brilho;
    bool tomDeCinza;
    int orientacao;

    float getLarguraAtual();
    float getAlturaAtual();
public:
    bool ativo;
    
    Image_scene(const char* caminho, float startX, float startY);
    virtual ~Image_scene();

    // metodos da interface
    void render() override;
    bool isInside(int mouseX, int mouseY) override;

    void mover(float dX, float dY) override;

    void setAtivo(bool estado) { ativo = estado; }

    void setBrilho(float novoBrilho) { brilho = novoBrilho; }
    void setTomDeCinza(bool estado) { tomDeCinza = estado; }

    void rotacionar90graus();
    
};

#endif