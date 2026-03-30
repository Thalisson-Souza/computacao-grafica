#pragma once

#ifndef RETANGULO_H
#define RETANGULO_H

#include "Drawable.h"

class Retangulo : public Drawable{
private:
	float x1, x2, y1, y2;
	bool desenhando = false;
	
	bool ativo = false; 

public:
	Retangulo(float x1, float y1, float x2, float y2);
	
	void render() override;
	void mouse(int button, int state, int mouseX, int mouseY) override;
	bool isInside(int x, int y) override;


	void iniciarDesenho(float mouseX, float mouseY);
	void atualizarDesenho(float mouseX, float mouseY);
	void finalizarDesenho(float mouseX, float mouseY);


	void setAtivo(bool estado) {
		ativo = estado;
	}
};




#endif 
