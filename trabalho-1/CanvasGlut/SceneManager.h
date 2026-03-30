#pragma once

#ifndef SCENEMANAGER_H
#define SCENEMANAGER_H

#include <vector>
#include "Drawable.h"
#include "Retangulo.h"

class SceneManager {
private:
	std::vector<Drawable*> objetosCena; // lista de objetos desenháveis na cena

public:
	void adicionarObjeto(Drawable* obj);
	void renderizarTodasCenas();
	void tratarMouseEmTodasCenas(int button, int state, int mouseX, int mouseY);

	void criarNovoRetangulo(int x, int y);
};


#endif

