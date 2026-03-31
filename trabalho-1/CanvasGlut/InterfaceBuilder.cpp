#include "InterfaceBuilder.h"

InterfaceBuilder::InterfaceBuilder(UI_manager& uiRef, SceneManager& sceneRef)
    : ui(uiRef), scene(sceneRef) {
}

void InterfaceBuilder::construir() {
    instanciarComponentes();
    registrarComponentes();
    configurarEventos();
}

void InterfaceBuilder::instanciarComponentes() {
    btnImg = new Botao(15, 635, 180, 50, "Inserir Imagem", "Inserir Imagem");
    btnRet = new Botao(220, 635, 270, 50, "Desenhar Retangulo: OFF", "Desenhar Retangulo: ON");
    slider = new Slider(720, 650, 210);
    chk = new Checkbox(650, 635, "Checkbox");
}

void InterfaceBuilder::registrarComponentes() {
    ui.adicionarComponente(btnImg);
    ui.adicionarComponente(btnRet);
    ui.adicionarComponente(slider);
    ui.adicionarComponente(chk);
}

void InterfaceBuilder::configurarEventos() {

    // O Botão de Imagem agora atua como um "Invocador"
    btnImg->setOnClick([this]() {
        // Manda o Gerente fabricar a imagem e colocar na cena
        this->scene.criarNovaImagem(".\\images\\img1_256x256.bmp", 200.0f, 200.0f);

        // Desliga o botão para que o próximo clique insira outra imagem
        this->btnImg->ativo = false;
        });

    // O Botão do Retângulo altera a ferramenta do mouse
    btnRet->setOnClick([this]() {
        if (this->btnRet->ativo) {
            this->scene.setModo(MODO_CRIAR_RETANGULO);
        }
        else {
            this->scene.setModo(MODO_SELECAO);
        }
        });
}