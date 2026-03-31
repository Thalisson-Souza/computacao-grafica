
//  Instruções:
//    Programa cheio de numeros magicos. Nao use isso nunca.
// *********************************************************************/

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

#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:4996)

//largura e altura inicial da tela . Alteram com o redimensionamento de tela.
int screenWidth = 1000, screenHeight = 750;

// largura e altura - controles.
int screenWidthControle = 1000, screenHeightControle = 150;


int opcao  = 50;//variavel global para selecao do que sera exibido na canvas.
int mouseX, mouseY; //variaveis globais do mouse para poder exibir dentro da render().

// Config do tamanho do botao de mostrar imagem
int BOTAO_IMG_X = 15;
int BOTAO_IMG_Y = 635;
int BOTAO_IMG_LARGURA = 180;
int BOTAO_IMG_ALTURA = 50;

// config do tam do botao do retangulo
int BOTAO_RET_X = 220;
int BOTAO_RET_Y = 635;
int BOTAO_RET_LARGURA = 270;
int BOTAO_RET_ALTURA = 50;


Slider* meuSlider;
Botao* botaoImagem;
Checkbox* minhaCheckbox;
Botao* botaoRetangulo;


UI_manager ui_manager;
SceneManager scene_manager;

Image_scene* minhaImagem;


void desenhaFundoTela() {
	// desenho de fundo da interface, cor azul escura
	CV::color(0.066f, 0.094f, 0.152f);
	CV::rectFill(0, 0, screenWidth, screenHeight);
}

void desenhaFundoControles() {
	// desenha de fundo area de botoes,checkbox,slider..;
	CV::color(0.121f, 0.160f, 0.215f);
	CV::rectFill(0, 600, screenWidthControle, screenHeightControle);
}

//funcao chamada continuamente. Deve-se controlar o que desenhar por meio de variaveis globais
//Todos os comandos para desenho na canvas devem ser chamados dentro da render().
//Deve-se manter essa função com poucas linhas de codigo.
void render()
{
	desenhaFundoTela();
	desenhaFundoControles();

	CV::color(0.290f, 0.333f, 0.407f);
	
	ui_manager.desenharTodos();
	scene_manager.renderizarTodasCenas();

   Sleep(10); //nao eh controle de FPS. Somente um limitador de FPS.
}

//funcao chamada toda vez que uma tecla for pressionada.
void keyboard(int key){
   printf("\nTecla: %d" , key);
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
   printf("\nLiberou: %d" , key);
}

//funcao para tratamento de mouse: cliques, movimentos e arrastos
void mouse(int button, int state, int wheel, int direction, int x, int y){
   mouseX = x; //guarda as coordenadas do mouse para exibir dentro da render()
   mouseY = y;

   printf("\nmouse %d %d %d %d %d %d", button, state, wheel, direction,  x, y);

   // componentes processam seus próprios mouses cliques
   ui_manager.tratarMouse(button, state, x, y);

   scene_manager.tratarMouseEmTodasCenas(button, state, x, y);
    
}

int main(void) {
   CV::init(&screenWidth, &screenHeight, "Thalisson Souza - GUI");

   // instancia a UI
   botaoImagem = new Botao(BOTAO_IMG_X, BOTAO_IMG_Y, BOTAO_IMG_LARGURA, BOTAO_IMG_ALTURA, "Mostrar Imagem", "Ocultar Imagem");
   botaoRetangulo = new Botao(BOTAO_RET_X, BOTAO_RET_Y, BOTAO_RET_LARGURA, BOTAO_RET_ALTURA, "desenhar retangulo: OFF", "desenhar retangulo: ON");
   meuSlider = new Slider(720, 650, 210);
   minhaCheckbox = new Checkbox(650, 635, "Checkbox");

   ui_manager.adicionarComponente(botaoImagem);
   ui_manager.adicionarComponente(botaoRetangulo);
   ui_manager.adicionarComponente(meuSlider);
   ui_manager.adicionarComponente(minhaCheckbox);

   botaoImagem->setOnClick([&]() {
	   minhaImagem->setAtivo(botaoImagem->ativo);
	   });

   botaoRetangulo->setOnClick([&]() {
	   if (botaoRetangulo->ativo) {
		   scene_manager.setModo(MODO_CRIAR_RETANGULO); // Liga a ferramenta de desenhar
	   }
	   else {
		   scene_manager.setModo(MODO_SELECAO);   // Volta para a seta normal (arrastar/excluir)
	   }
	   });

   // instancia a cena
   minhaImagem = new Image_scene(".\\images\\img4.bmp", 200.0f, 200.0f);

   scene_manager.adicionarObjeto(minhaImagem);

   CV::run();
}
