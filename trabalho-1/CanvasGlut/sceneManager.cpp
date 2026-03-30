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

void SceneManager::criarNovoRetangulo(int x, int y) {
	Retangulo* novoRetangulo = new Retangulo((float)x, (float)y, (float)x, (float)y);

	novoRetangulo->setAtivo(true); // ativa o retângulo para começar a desenhar
	objetosCena.push_back(novoRetangulo);
}