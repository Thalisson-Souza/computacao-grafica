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
    botaoCheckbox = new Checkbox(CheckboxPadrao::X, CheckboxPadrao::Y, "Tons de Cinza");

	botaoRotacionarImagem = new Botao(BotaoRotacionarImagem::X, BotaoRotacionarImagem::Y, BotaoRotacionarImagem::LARGURA, BotaoRotacionarImagem::ALTURA, "Girar imagem", "Girar imagem");
}

void InterfaceBuilder::registrarComponentes() {
    ui.adicionarComponente(botaoImagem);
    ui.adicionarComponente(botaoRetangulo);
    ui.adicionarComponente(botaoSlider);
    ui.adicionarComponente(botaoCheckbox);
	ui.adicionarComponente(botaoRotacionarImagem);
}

void InterfaceBuilder::configurarEventos() {

    // O Botão de Imagem agora atua como um "Invocador"
    botaoImagem->setOnClick([this]() {
        this->scene.criarNovaImagem(".\\images\\pedroEsponja.bmp", 200.0f, 200.0f);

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


    // Slider de Brilho
    botaoSlider->setOnChange([this](float valor) {
        // A multiplicação por 2 altera o range de (0 a 1) para (0 a 2.0). 
        // O valor 0.5 do slider multiplicando por 2 será o "1.0f", ou seja: brilho normal.
        float brilhoMinimo = 0.2f;
        float brilhoMaximo = 2.0f;

        float novoBrilho = brilhoMinimo + (brilhoMaximo - brilhoMinimo) * valor;
        this->scene.aplicarEfeitosImagens(novoBrilho, this->botaoCheckbox->marcado);
        });

    // Checkbox de Tons de Cinza
    botaoCheckbox->setOnChange([this](bool marcado) {
        float brilhoAtual = this->botaoSlider->valor * 2.0f;
        this->scene.aplicarEfeitosImagens(brilhoAtual, marcado);
        });

    botaoRotacionarImagem->setOnClick([this]() {
        // Invoca o método público criado na SceneManager para rotacionar
        this->scene.rotacionarObjetoSelecionado();

        // Volta o botão para false (desligado) caso seja apenas um clique de ação
        //is->botaoRotacionarImagem->ativo = false;
        });
}