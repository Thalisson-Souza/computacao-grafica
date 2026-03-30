#include "Retangulo.h"
#include "gl_canvas2d.h" 
#include <stdio.h> 


Retangulo::Retangulo(float x1, float y1, float x2, float y2) {
	this->x1 = x1;
	this->y1 = y1;
	this->x2 = x2;
	this->y2 = y2;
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

void Retangulo::mouse(int button, int state, int mouseX, int mouseY) {
	if (!ativo) return;

	if (button == 0 && state == 0 && mouseY < 600) {  // clicou
		iniciarDesenho(mouseX, mouseY);
	}
	else if (button == -2 && state == -2) { // arrastando
		atualizarDesenho(mouseX, mouseY);
	}
	else if (button == 0 && state == 1) { // soltou
		finalizarDesenho(mouseX, mouseY);

		ativo = false;
	}
}

bool Retangulo::isInside(int x, int y) { // implementar ainda
	return false; 
}



void Retangulo::iniciarDesenho(float mouseX, float mouseY) {
	x1 = mouseX;
	y1 = mouseY;
	x2 = mouseX;
	y2 = mouseY;
	desenhando = true;
}


void Retangulo::atualizarDesenho(float mouseX, float mouseY) {
	if (desenhando) {
		x2 = mouseX;
		y2 = mouseY;
	}
}

void Retangulo::finalizarDesenho(float mouseX, float mouseY) {
	if (desenhando) {
		x2 = mouseX;
		y2 = mouseY;
		desenhando = false;
	}
}



