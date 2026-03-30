#include "ImageScene.h"

Image_scene::Image_scene(const char* caminho, float startX, float startY) {
    imagem = new Bmp(caminho);
    imagem->convertBGRtoRGB(); // carrega e converte a imagem
    posImagemX = startX;
    posImagemY = startY;
    ativo = false; 
}

void Image_scene::render() {
    if (!ativo || imagem == NULL) return; // desenha se estiver ativa

    CV::translate(posImagemX, posImagemY);
    imagem->render();
    CV::translate(0, 0);
}


bool Image_scene::isInside(int x, int y) {
    if (imagem == NULL) return false;
    return (x >= posImagemX && x <= posImagemX + imagem->getWidth() &&
        y >= posImagemY && y <= posImagemY + imagem->getHeight());
}

void Image_scene::mover(float dX, float dY) {
    posImagemX += dX;
    posImagemY += dY;

    if (posImagemX < limiteTelaEsq) posImagemX = limiteTelaEsq;
    if (posImagemX > limiteTelaDir - imagem->getWidth()) posImagemX = limiteTelaDir - imagem->getWidth();
    if (posImagemY < limiteTelaBaixo) posImagemY = limiteTelaBaixo;
    if (posImagemY > limiteTelaCima - imagem->getHeight()) posImagemY = limiteTelaCima - imagem->getHeight();

}

//void Image_scene::mouse(int button, int state, int mouseX, int mouseY) {
//    if (!ativo) return;
//
//    if (button == 0 && state == 0) { // clicou
//        if (isInside(mouseX, mouseY)) {
//            arrastando = true;
//            arrastoX = mouseX - posImagemX;
//            arrastoY = mouseY - posImagemY;
//        }
//    }
//
//    if (button == 0 && state == 1) { // soltou
//        arrastando = false;
//    }
//
//    if (button == -2) {
//        if (arrastando) {
//            posImagemX = mouseX - arrastoX;
//            posImagemY = mouseY - arrastoY;
//
//            // colisão?
//            if (posImagemX < limiteTelaEsq) posImagemX = limiteTelaEsq;
//            if (posImagemX > limiteTelaDir - imagem->getWidth()) posImagemX = limiteTelaDir - imagem->getWidth();
//
//            if (posImagemY < limiteTelaBaixo) posImagemY = limiteTelaBaixo;
//            if (posImagemY > limiteTelaCima - imagem->getHeight()) posImagemY = limiteTelaCima - imagem->getHeight();
//        }
//    }
//}