#pragma once

#ifndef SCENEMANAGER_H
#define SCENEMANAGER_H

#include <vector>
#include "Drawable.h"
#include "Retangulo.h"

class SceneManager {
private:
	std::vector<Drawable*> objetosCena; // lista de objetos desenháveis na cena

	Drawable* objetoSelecionado = nullptr;
	Retangulo* retanguloSendoDesenhado = nullptr;

	int ultimoMouseX = 0;
	int ultimoMouseY = 0;

	bool modoCriarRetangulo = false;
	float LIMITE_Y_CENA = 600.0f;

public:
	void adicionarObjeto(Drawable* obj);
	void renderizarTodasCenas();

	void setModoCriarRetangulo(bool ativo);
	void tratarMouseEmTodasCenas(int button, int state, int mouseX, int mouseY);


private:
	Drawable* encontrarObjetoEmCima(int mouseX, int mouseY);
};


#endif

