#include "Retangulo.h"
#include "gl_canvas2d.h" 
#include <stdio.h> 


Retangulo::Retangulo(float xInicial, float yInicial) {
	this->x1 = xInicial;
	this->y1 = yInicial;
	this->x2 = xInicial;
	this->y2 = yInicial;
	
	this->desenhando = true;
	this->ativo = true;
}

void Retangulo::render() {
	if (!ativo && !desenhando && x1 == -1) return;
	
	if(desenhando){
		CV::color(Cores::RETANGULO_DESENHANDO_R, Cores::RETANGULO_DESENHANDO_G, Cores::RETANGULO_DESENHANDO_B);
	}
	else {
		CV::color(Cores::BORDA_R, Cores::BORDA_G, Cores::BORDA_B); // cor do contorno
	}
	CV::rect(x1, y1, x2, y2);   // contorno
}




bool Retangulo::isInside(int mouseX, int mouseY) { // implementar ainda
	if (desenhando) return false;

	return (mouseX >= getMinX() && mouseX <= getMaxX() &&
		mouseY >= getMinY() && mouseY <= getMaxY());
}

void Retangulo::mover(float dX, float dY) {
	x1 += dX;
	y1 += dY;
	x2 += dX;
	y2 += dY;

	float margemBordaEsq = Cena::LIMITE_ESQUERDA + 1.0f;
	if (getMinX() < Cena::LIMITE_ESQUERDA + margemBordaEsq) {
		float correcao = (Cena::LIMITE_ESQUERDA + margemBordaEsq) - getMinX();
		x1 += correcao;
		x2 += correcao;
	}
	else if (getMaxX() > Cena::LIMITE_DIREITA) {
		float correcao = Cena::LIMITE_DIREITA - getMaxX();
		x1 += correcao;
		x2 += correcao;
	}

	if (getMinY() < Cena::LIMITE_BAIXO) {
		float correcao = Cena::LIMITE_BAIXO - getMinY();
		y1 += correcao;
		y2 += correcao;
	}
	else if (getMaxY() > Cena::LIMITE_CIMA) {
		float correcao = Cena::LIMITE_CIMA - getMaxY();
		y1 += correcao;
		y2 += correcao;
	}
}

void Retangulo::atualizarFim(float mouseX, float mouseY) {
	if (desenhando) {
		x2 = mouseX;
		y2 = mouseY;
	}
}

void Retangulo::finalizar() {
	desenhando = false;
	ativo = false;
}

