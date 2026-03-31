
/*
	TRABALHO 1 - Computação Gráfica - 2026.1
	Thalisson Souza

	ITENS IMPLEMENTADOS:
	- [Obrigatório] Estruturação com lógica orientada a objetos (uso de UI_manager e SceneManager)
	- [Obrigatório] Componentes solicitados: 2 Botões, 1 Slider (controla a opacidade/brilho), 1 Checkbox (exibe contornos)
	- [Obrigatório] Retângulos: Permite arrastar para desenhar e mover posteriormente.
	- [Obrigatório] Imagem BMP: Carregamento do arquivo .bmp e movimentação com o mouse.
	- [Extra] (Insira aqui caso tenha feito algo além do exigido)


	INSTRUÇÕES DE USO:
	- Botão Esquerdo do Mouse: 
		- Na guia de controles superior: interage com os botões, arrasta slider, clica checkbox, entra modo desenho de retangulos.

	- No modo desenho de retângulos: clicar e arrastar para desenhar um retângulo de tamanho a sua escolha.
	- Mover retângulos: deve desativar modo desenho ("Desenhar retângulo: OFF"), clicar em um para selecionar e arrasta para mover.
	- Mover imagems: clicar e arrastar para mover a imagem pela tela.
*/


#include <GL/glut.h>
#include <GL/freeglut_ext.h> //callback da wheel do mouse.

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "gl_canvas2d.h"
#include "Bmp.h"
#include "Slider.h"
#include "Botao.h"
#include "Checkbox.h"

#include "Retangulo.h"

#include "ImageScene.h"

#include "UI_manager.h"
#include "SceneManager.h"

#include "InterfaceBuilder.h"
#include "Constants.h"

#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:4996)

//largura e altura inicial da tela . Alteram com o redimensionamento de tela.
int screenWidth = Janela::LARGURA_TELA, screenHeight = Janela::ALTURA_TELA;

// largura e altura - controles.
int screenWidthControle = Painel::LARGURA, screenHeightControle = Painel::ALTURA;


int opcao  = 50;//variavel global para selecao do que sera exibido na canvas.
int mouseX, mouseY; //variaveis globais do mouse para poder exibir dentro da render().

//// Config do tamanho do botao de mostrar imagem
//int BOTAO_IMG_X = 15;
//int BOTAO_IMG_Y = 635;
//int BOTAO_IMG_LARGURA = 180;
//int BOTAO_IMG_ALTURA = 50;
//
//// config do tam do botao do retangulo
//int BOTAO_RET_X = 220;
//int BOTAO_RET_Y = 635;
//int BOTAO_RET_LARGURA = 270;
//int BOTAO_RET_ALTURA = 50;


UI_manager ui_manager;
SceneManager scene_manager;

void desenhaFundoTela() {
	// desenho de fundo da interface, cor azul escura
	CV::color(Cores::FUNDO_R, Cores::FUNDO_G, Cores::FUNDO_B);
	CV::rectFill(0, 0, screenWidth, screenHeight);
}

void desenhaFundoControles() {
	// desenha de fundo area de botoes,checkbox,slider..;
	CV::color(Cores::FUNDO_CONTROLES_R, Cores::FUNDO_CONTROLES_G, Cores::FUNDO_CONTROLES_B);
	CV::rectFill(0, Painel::POSICAO_Y, screenWidthControle, screenHeightControle);
}

//funcao chamada continuamente. Deve-se controlar o que desenhar por meio de variaveis globais
//Todos os comandos para desenho na canvas devem ser chamados dentro da render().
//Deve-se manter essa função com poucas linhas de codigo.
void render()
{
	desenhaFundoTela();
	desenhaFundoControles();

	ui_manager.desenharTodos();
	scene_manager.renderizarTodasCenas();

   Sleep(10); //nao eh controle de FPS. Somente um limitador de FPS.
}

//funcao chamada toda vez que uma tecla for pressionada.
void keyboard(int key){
	//printf("\nTecla: %d", key);
   if( key < 200 ){
      opcao = key;
   }

   switch(key){
      case 27:
	     exit(0);
	  break;

   }
}

//funcao chamada toda vez que uma tecla for liberada
void keyboardUp(int key){
   //printf("\nLiberou: %d" , key);
}

//funcao para tratamento de mouse: cliques, movimentos e arrastos
void mouse(int button, int state, int wheel, int direction, int x, int y){
   mouseX = x; //guarda as coordenadas do mouse para exibir dentro da render()
   mouseY = y;

   //printf("\nmouse %d %d %d %d %d %d", button, state, wheel, direction,  x, y);

   // componentes processam seus próprios mouses cliques
   ui_manager.tratarMouse(button, state, x, y);

   scene_manager.tratarMouseEmTodasCenas(button, state, x, y);
    
}

int main(void) {
   CV::init(&screenWidth, &screenHeight, "Thalisson Souza - GUI");

   InterfaceBuilder builder(ui_manager, scene_manager);
   builder.construir();


   CV::run();
}
