#include "InterfaceBuilder.h"
#include "Constants.h"

InterfaceBuilder::InterfaceBuilder(UI_manager& uiRef, SceneManager& sceneRef)
    : ui(uiRef), scene(sceneRef) {
}

void InterfaceBuilder::construir() {
    instanciarComponentes();
    registrarComponentes();
    configurarEventos();
}

void InterfaceBuilder::instanciarComponentes() {
    botaoImagem = new Botao(BotaoImagem::X, BotaoImagem::Y, BotaoImagem::LARGURA, BotaoImagem::ALTURA, "Inserir Imagem", "Inserir Imagem");
    botaoRetangulo = new Botao(BotaoRetangulo::X, BotaoRetangulo::Y, BotaoRetangulo::LARGURA, BotaoRetangulo::ALTURA, "Desenhar Retangulo: OFF", "Desenhar Retangulo: ON");
    botaoSlider = new Slider(SliderPadrao::X, SliderPadrao::Y, SliderPadrao::LARGURA);
    botaoCheckbox = new Checkbox(CheckboxPadrao::X, CheckboxPadrao::Y, "Checkbox");
}

void InterfaceBuilder::registrarComponentes() {
    ui.adicionarComponente(botaoImagem);
    ui.adicionarComponente(botaoRetangulo);
    ui.adicionarComponente(botaoSlider);
    ui.adicionarComponente(botaoCheckbox);
}

void InterfaceBuilder::configurarEventos() {

    // O Botão de Imagem agora atua como um "Invocador"
    botaoImagem->setOnClick([this]() {
        // Manda o Gerente fabricar a imagem e colocar na cena
        this->scene.criarNovaImagem(".\\images\\img1_256x256.bmp", 200.0f, 200.0f);

        // Desliga o botão para que o próximo clique insira outra imagem
        this->botaoImagem->ativo = false;
        });

    // O Botão do Retângulo altera a ferramenta do mouse
    botaoRetangulo->setOnClick([this]() {
        if (this->botaoRetangulo->ativo) {
            this->scene.setModo(MODO_CRIAR_RETANGULO);
        }
        else {
            this->scene.setModo(MODO_SELECAO);
        }
        });
}