#pragma once

#ifndef SCENEMANAGER_H
#define SCENEMANAGER_H

#include <vector>
#include "Drawable.h"
#include "Retangulo.h"
#include "Constants.h"

enum ModoCriacao {
	MODO_SELECAO,
	MODO_CRIAR_RETANGULO
};	


class SceneManager {
private:
	std::vector<Drawable*> objetosCena; // lista de objetos desenháveis na cena

	Drawable* objetoSelecionado = nullptr;
	Retangulo* retanguloSendoDesenhado = nullptr;

	int ultimoMouseX = 0;
	int ultimoMouseY = 0;

	bool modoCriarRetangulo = false;
	float LIMITE_Y_CENA = Cena::LIMITE_CIMA;

	ModoCriacao modoAtual = MODO_SELECAO;

public:
	void adicionarObjeto(Drawable* obj);
	void renderizarTodasCenas();

	void setModo(ModoCriacao novoModo);

	void tratarMouseEmTodasCenas(int button, int state, int mouseX, int mouseY);

	void criarNovaImagem(const char* caminho, float x, float y);

private:
	Drawable* encontrarObjetoEmCima(int mouseX, int mouseY);

	void lidarComCriacao(int button, int state, int mouseX, int mouseY);
	void lidarComSelecaoEArrasto(int button, int state, int mouseX, int mouseY);
	void removerObjetoSelecionado(int mouseX, int mouseY); 
};


#endif

