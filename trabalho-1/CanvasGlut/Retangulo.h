#pragma once

#ifndef RETANGULO_H
#define RETANGULO_H

#include "Drawable.h"
#include "Constants.h"

class Retangulo : public Drawable{
private:
	float x1, x2, y1, y2;
	bool desenhando = false;
	
	bool ativo = false; 

public:
	Retangulo(float xInicial, float yInicial);
	
	void render() override;
	bool isInside(int x, int y) override;

	void mover(float dX, float dY) override;

	void atualizarFim(float mouseX, float mouseY);
	void finalizar();



	void setAtivo(bool estado) {
		ativo = estado;
	}

	bool estaDesenhando() const {
		return desenhando;
	}
};




#endif 
