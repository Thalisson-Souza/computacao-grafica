#pragma once

#ifndef DRAWABLE_H
#define DRAWABLE_H


class Drawable {
public:
	virtual void render() = 0; 
	virtual void mouse(int button, int state, int mouseX, int mouseY) = 0;
	virtual bool isInside(int x, int y) = 0;
};




#endif