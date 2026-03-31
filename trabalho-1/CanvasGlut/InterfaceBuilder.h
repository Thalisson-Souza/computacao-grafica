#pragma once

#ifndef INTERFACE_BUILDER_H
#define INTERFACE_BUILDER_H

#include "UI_manager.h"
#include "SceneManager.h"
#include "Botao.h"
#include "Slider.h"
#include "Checkbox.h"

class InterfaceBuilder {
private:
    UI_manager& ui;
    SceneManager& scene;

    Botao* botaoImagem = nullptr;
    Botao* botaoRetangulo = nullptr;
	Botao* botaoRotacionarImagem = nullptr;
    Slider* botaoSlider = nullptr;
    Checkbox* botaoCheckbox = nullptr;

    void instanciarComponentes();
    void registrarComponentes();
    void configurarEventos();

public:
    InterfaceBuilder(UI_manager& uiRef, SceneManager& sceneRef);
    void construir();
};

#endif