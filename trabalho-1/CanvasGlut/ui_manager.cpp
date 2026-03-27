#include "UI_manager.h"

void UI_manager::adicionarComponente(UI_Component* comp) {
    componentes.push_back(comp);
}

// desenha todos componentes da lista
void UI_manager::desenharTodos() {
    for (UI_Component* comp : componentes) {
        comp->desenha();
    }
}

// trata o mouse(evento) para todos os componentes
void UI_manager::tratarMouse(int button, int state, int mouseX, int mouseY) {
    for (UI_Component* comp : componentes) {
        comp->mouse(button, state, mouseX, mouseY);
    }
}