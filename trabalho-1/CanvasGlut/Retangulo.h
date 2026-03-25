#pragma once

#ifndef RETANGULO_H
#define RETANGULO_H


class Retangulo {
private:
	float x1, x2, y1, y2;

	bool desenhando = false;


public:
	Retangulo(float x1, float y1, float x2, float y2);
	void desenha();

	void iniciarDesenho(float mouseX, float mouseY);
	void atualizarDesenho(float mouseX, float mouseY);
	void finalizarDesenho(float mouseX, float mouseY);

	void tratarCliqueMouse(int button, int state, int mouseX, int mouseY, bool ativo);
};




#endif 
