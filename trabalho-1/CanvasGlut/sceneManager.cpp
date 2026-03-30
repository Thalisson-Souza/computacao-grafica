#include "SceneManager.h"

void SceneManager::adicionarObjeto(Drawable* obj) {
	objetosCena.push_back(obj);
}

void SceneManager::renderizarTodasCenas() {
	for (Drawable* obj : objetosCena) {
		obj->render();
	}
}

void SceneManager::tratarMouseEmTodasCenas(int button, int state, int mouseX, int mouseY) {
	for (Drawable* obj : objetosCena) {
		obj->mouse(button, state, mouseX, mouseY);
	}
}