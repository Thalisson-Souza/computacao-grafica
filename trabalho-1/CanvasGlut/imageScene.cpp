#include "ImageScene.h"


Image_scene::Image_scene(const char* caminho, float startX, float startY) {
    imagem = new Bmp(caminho);
    imagem->convertBGRtoRGB(); // carrega e converte a imagem
    posImagemX = startX;
    posImagemY = startY;
    ativo = false; 

    brilho = 1.0f;
    tomDeCinza = false;
	orientacao = 0;
}

Image_scene::~Image_scene() {
    if (imagem != NULL) {
        delete imagem;
    }
}

float Image_scene::getLarguraAtual() {
    if (orientacao % 2 != 0) return (float)imagem->getHeight();
    return (float)imagem->getWidth();
}

float Image_scene::getAlturaAtual() {
    if (orientacao % 2 != 0) return (float)imagem->getWidth();
    return (float)imagem->getHeight();
}

void Image_scene::render() {
    if (!ativo || imagem == NULL) return; // desenha se estiver ativa

    CV::translate(posImagemX, posImagemY);
    imagem->render(brilho, tomDeCinza, orientacao);
    CV::translate(0, 0);
}


bool Image_scene::isInside(int mouseX, int mouseY) {
    if (imagem == NULL) return false;

    float largura = getLarguraAtual();
    float altura = getAlturaAtual();

    return (mouseX >= posImagemX && mouseX <= posImagemX + largura &&
        mouseY >= posImagemY && mouseY <= posImagemY + altura);
}

void Image_scene::mover(float dX, float dY) {
    posImagemX += dX;
    posImagemY += dY;

    float largura = getLarguraAtual();
    float altura = getAlturaAtual();

    if (posImagemX < limiteTelaEsq) posImagemX = limiteTelaEsq;
    if (posImagemX > limiteTelaDir - largura) posImagemX = limiteTelaDir - largura;
    if (posImagemY < limiteTelaBaixo) posImagemY = limiteTelaBaixo;
    if (posImagemY > limiteTelaCima - altura) posImagemY = limiteTelaCima - altura;

}

void Image_scene::rotacionar90graus() {
    orientacao = (orientacao + 1) % 4; 
}