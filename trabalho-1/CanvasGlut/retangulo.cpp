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
		CV::color(1.0f, 0.0f, 0.0f);
	}
	else {
		CV::color(0.86f, 0.92f, 0.99f); // cor do contorno
	}
		CV::rect(x1, y1, x2, y2);   // contorno
}


bool Retangulo::isInside(int mouseX, int mouseY) { // implementar ainda
	if (desenhando) return false;

	float minX = (x1 < x2) ? x1 : x2;
	float maxX = (x1 > x2) ? x1 : x2;
	float minY = (y1 < y2) ? y1 : y2;
	float maxY = (y1 > y2) ? y1 : y2;

	return (mouseX >= minX && mouseX <= maxX &&
		mouseY >= minY && mouseY <= maxY);
}

void Retangulo::mover(float dX, float dY) {
	x1 += dX;
	y1 += dY;
	x2 += dX;
	y2 += dY;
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

