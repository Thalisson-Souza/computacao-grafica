#include "SceneManager.h"

void SceneManager::adicionarObjeto(Drawable* obj) {
	objetosCena.push_back(obj);
}

void SceneManager::renderizarTodasCenas() {
	for (Drawable* obj : objetosCena) {
		obj->render();
	}
}

void SceneManager::setModo(ModoCriacao novoModo) {
    modoAtual = novoModo;
}

Drawable* SceneManager::encontrarObjetoEmCima(int mouseX, int mouseY) {
    for (int i = (int)objetosCena.size() - 1; i >= 0; i--) {
        if (objetosCena[i]->isInside(mouseX, mouseY)) {
            return objetosCena[i];
        }
    }
    return nullptr;
}

void SceneManager::tratarMouseEmTodasCenas(int button, int state, int mouseX, int mouseY) {
    // 1. Proteção da UI (Não deixa desenhar em cima dos botões)
    if (mouseY >= LIMITE_Y_CENA) return;

    // 2. Direciona o tráfego dependendo da ferramenta ativa
    if (modoAtual == MODO_CRIAR_RETANGULO) {
        lidarComCriacao(button, state, mouseX, mouseY);
    }
    else if (modoAtual == MODO_SELECAO) {
        lidarComSelecaoEArrasto(button, state, mouseX, mouseY);
    }
}

void SceneManager::lidarComCriacao(int button, int state, int mouseX, int mouseY) {
    if (button == 0 && state == 0) { // Começou a clicar
        retanguloSendoDesenhado = new Retangulo((float)mouseX, (float)mouseY);
        objetosCena.push_back(retanguloSendoDesenhado);
    }
    else if (button == -2 && retanguloSendoDesenhado != nullptr) { // Esticando
        retanguloSendoDesenhado->atualizarFim((float)mouseX, (float)mouseY);
    }
    else if (button == 0 && state == 1 && retanguloSendoDesenhado != nullptr) { // Soltou
        retanguloSendoDesenhado->atualizarFim((float)mouseX, (float)mouseY);
        retanguloSendoDesenhado->finalizar();
        retanguloSendoDesenhado = nullptr; // Solta da memória de criação
    }
}

void SceneManager::lidarComSelecaoEArrasto(int button, int state, int mouseX, int mouseY) {

    // Botão Esquerdo (0): Pegar e Mover
    if (button == 0 && state == 0) {
        objetoSelecionado = encontrarObjetoEmCima(mouseX, mouseY);
        ultimoMouseX = mouseX;
        ultimoMouseY = mouseY;
    }
    else if (button == -2 && objetoSelecionado != nullptr) {
        float dX = (float)(mouseX - ultimoMouseX);
        float dY = (float)(mouseY - ultimoMouseY);
        objetoSelecionado->mover(dX, dY);
        ultimoMouseX = mouseX;
        ultimoMouseY = mouseY;
    }
    else if (button == 0 && state == 1) {
        objetoSelecionado = nullptr;
    }

    // Botão Direito (2): Excluir (Requisito obrigatório do trabalho)
    if (button == 2 && state == 0) {
        removerObjetoSelecionado(mouseX, mouseY);
    }
}

void SceneManager::removerObjetoSelecionado(int mouseX, int mouseY) {
    Drawable* alvo = encontrarObjetoEmCima(mouseX, mouseY);
    if (alvo != nullptr) {
        // Acha o objeto na lista do vetor
        auto it = std::find(objetosCena.begin(), objetosCena.end(), alvo);
        if (it != objetosCena.end()) {
            objetosCena.erase(it); // Tira da lista
            delete alvo;           // Libera a memória RAM (Importante em C++!)
        }
        if (objetoSelecionado == alvo) {
            objetoSelecionado = nullptr; // Evita bugar se tentar arrastar um fantasma
        }
    }
}

//void SceneManager::tratarMouseEmTodasCenas(int button, int state, int mouseX, int mouseY) {
//    if (mouseY >= LIMITE_Y_CENA) return;
//
//    if (modoCriarRetangulo) {
//        if (button == 0 && state == 0) {
//            retanguloSendoDesenhado = new Retangulo((float)mouseX, (float)mouseY);
//            objetosCena.push_back(retanguloSendoDesenhado);
//        }
//        else if (button == -2 && retanguloSendoDesenhado != nullptr) {
//            retanguloSendoDesenhado->atualizarFim((float)mouseX, (float)mouseY);
//        }
//        else if (button == 0 && state == 1 && retanguloSendoDesenhado != nullptr) {
//            retanguloSendoDesenhado->atualizarFim((float)mouseX, (float)mouseY);
//            retanguloSendoDesenhado->finalizar();
//            retanguloSendoDesenhado = nullptr;
//        }
//        return;
//    }
//
//    if (button == 0 && state == 0) {
//        objetoSelecionado = encontrarObjetoEmCima(mouseX, mouseY);
//        ultimoMouseX = mouseX;
//        ultimoMouseY = mouseY;
//    }
//    else if (button == -2 && objetoSelecionado != nullptr) {
//        float dX = (float)(mouseX - ultimoMouseX);
//        float dY = (float)(mouseY - ultimoMouseY);
//
//        objetoSelecionado->mover(dX, dY);
//
//        ultimoMouseX = mouseX;
//        ultimoMouseY = mouseY;
//    }
//    else if (button == 0 && state == 1) {
//        objetoSelecionado = nullptr;
//    }
//}

