#include "SceneManager.h"
#include "ImageScene.h"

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


void SceneManager::criarNovaImagem(const char* caminho, float x, float y) {
    Image_scene* novaImagem = new Image_scene(caminho, x, y);
    novaImagem->setAtivo(true);

    novaImagem->setBrilho(nivelBrilho);
    novaImagem->setTomDeCinza(estadoCinza);

    objetosCena.push_back(novaImagem);
}

void SceneManager::aplicarEfeitosImagens(float brilho, bool cinza) {
    // Salva o estado atual no manager para eventuais novas imagens
    nivelBrilho = brilho;
    estadoCinza = cinza;

    // Atualiza todas as imagens que já estão desenhadas na cena
    for (Drawable* obj : objetosCena) {
        // Usa o dynamic_cast para extrair apenas quem é Image_scene (ignora os retângulos)
        Image_scene* img = dynamic_cast<Image_scene*>(obj);
        if (img != nullptr) {
            img->setBrilho(nivelBrilho);
            img->setTomDeCinza(estadoCinza);
        }
    }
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
    if (mouseY >= Cena::LIMITE_CIMA) return;

    if (button == 2 && state == 0) {
        removerObjetoSelecionado(mouseX, mouseY);
        return; 
    }

    if (modoAtual == MODO_CRIAR_RETANGULO) {
        lidarComCriacao(button, state, mouseX, mouseY);
    }
    else if (modoAtual == MODO_SELECAO) {
        lidarComSelecaoEArrasto(button, state, mouseX, mouseY);
    }
}

void SceneManager::lidarComCriacao(int button, int state, int mouseX, int mouseY) {
    if (button == 0 && state == 0) { // clicou
        retanguloSendoDesenhado = new Retangulo((float)mouseX, (float)mouseY);
        objetosCena.push_back(retanguloSendoDesenhado);
    }
    else if (button == -2 && retanguloSendoDesenhado != nullptr) { // desenhando arrastandop
        retanguloSendoDesenhado->atualizarFim((float)mouseX, (float)mouseY);
    }
    else if (button == 0 && state == 1 && retanguloSendoDesenhado != nullptr) { // soltou
        retanguloSendoDesenhado->atualizarFim((float)mouseX, (float)mouseY);
        retanguloSendoDesenhado->finalizar();
        retanguloSendoDesenhado = nullptr;
    }
}

void SceneManager::lidarComSelecaoEArrasto(int button, int state, int mouseX, int mouseY) {

    // mouse esquerdo: pegar e Mover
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

    // mouse direito: exclui itens
    if (button == 2 && state == 0) {
        removerObjetoSelecionado(mouseX, mouseY);
    }
}

void SceneManager::removerObjetoSelecionado(int mouseX, int mouseY) {
    Drawable* alvo = encontrarObjetoEmCima(mouseX, mouseY);
    if (alvo != nullptr) {
        auto it = std::find(objetosCena.begin(), objetosCena.end(), alvo);
        if (it != objetosCena.end()) {
            objetosCena.erase(it); 
            delete alvo;           
        }
        if (objetoSelecionado == alvo) {
            objetoSelecionado = nullptr;
        }
    }
}

void SceneManager::rotacionarObjetoSelecionado() {
    for (int i = (int)objetosCena.size() - 1; i >= 0; i--) {
        Image_scene* img = dynamic_cast<Image_scene*>(objetosCena[i]);
        if (img != nullptr) {
            img->rotacionar90graus();
            break;
        }
    }
}
