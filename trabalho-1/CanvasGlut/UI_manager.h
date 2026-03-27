#pragma once

#ifndef UI_MANAGER_H
#define UI_MANAGER_H

#include <vector>
#include "UI_Component.h"

class UI_manager {
private:
    // lista que guarda ponteiros os componentes
    std::vector<UI_Component*> componentes;

public:
    // add um novo componente na lista
    void adicionarComponente(UI_Component* comp);

	// desenha todos componentes da lista
    void desenharTodos();

    // trata o mouse(evento) para todos os componentes
    void tratarMouse(int button, int state, int mouseX, int mouseY);
};

#endif