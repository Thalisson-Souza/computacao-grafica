#pragma once

#ifndef DRAWABLE_H
#define DRAWABLE_H


class Drawable {
public:
	virtual ~Drawable() = default; // destrutor virtual para permitir destruição correta dos objetos derivados

	virtual void render() = 0; 
	virtual bool isInside(int x, int y) = 0;

	virtual void mover(float dX, float dY) = 0;
};




#endif