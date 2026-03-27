#pragma once

#ifndef UI_COMPONENT_H
#define UI_COMPONENT_H

class UI_Component {
public: 
	virtual void desenha() = 0; 
	virtual void mouse(int button, int state, int mouseX, int mouseY) = 0;
};




#endif