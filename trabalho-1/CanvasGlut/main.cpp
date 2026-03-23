/*********************************************************************
// Canvas para desenho, criada sobre a API OpenGL. Nao eh necessario conhecimentos de OpenGL para usar.
//  Autor: Cesar Tadeu Pozzer
//         08/2025
//
//  Pode ser utilizada para fazer desenhos, animacoes, e jogos simples.
//  Tem tratamento de mouse e teclado
//  Estude o OpenGL antes de tentar compreender o arquivo gl_canvas.cpp
//
//  Versao 2.1
//
//  Instruções:
//	  Para alterar a animacao, digite numeros entre 1 e 3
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


#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:4996)

//largura e altura inicial da tela . Alteram com o redimensionamento de tela.
int screenWidth = 1000, screenHeight = 750;

// largura e altura - controles.
int screenWidthControle = 1000, screenHeightControle = 150;


int opcao  = 50;//variavel global para selecao do que sera exibido na canvas.
int mouseX, mouseY; //variaveis globais do mouse para poder exibir dentro da render().

int BOTAO_IMG_X = 15;
int BOTAO_IMG_Y = 635;
int BOTAO_IMG_LARGURA = 180;
int BOTAO_IMG_ALTURA = 50;


Slider* meuSlider;
Botao* meuBotao;
Checkbox* minhaCheckbox;
Bmp* imagem1;


//funcao chamada continuamente. Deve-se controlar o que desenhar por meio de variaveis globais
//Todos os comandos para desenho na canvas devem ser chamados dentro da render().
//Deve-se manter essa função com poucas linhas de codigo.
void render()
{
	CV::translate(0, 0);

	// desenho de fundo 
	CV::color(0.066f, 0.094f, 0.152f);
	CV::rectFill(0, 0, screenWidth, screenHeight);

	// desenha de fundo area de botoes,checkbox,slider..;
	CV::color(0.121f, 0.160f, 0.215f);
	CV::rectFill(0, 600, screenWidthControle, screenHeightControle);

	CV::color(0.290f, 0.333f, 0.407f);

	meuBotao->desenhaBotao();
	meuSlider->desenharSlider();
	minhaCheckbox->desenharCheckbox();

	if (meuBotao->ativo && imagem1 != NULL) {
        float centroX = (screenWidth - imagem1->getWidth()) / 2.0f;
        float centroY = (screenHeight - imagem1->getHeight()) / 2.0f;
        CV::translate(centroX, centroY);

        imagem1->render();
	}

   Sleep(10); //nao eh controle de FPS. Somente um limitador de FPS.
}

//funcao chamada toda vez que uma tecla for pressionada.
void keyboard(int key)
{
   printf("\nTecla: %d" , key);
   if( key < 200 )
   {
      opcao = key;
   }

   switch(key)
   {
      case 27:
	     exit(0);
	  break;

   }
}

//funcao chamada toda vez que uma tecla for liberada
void keyboardUp(int key)
{
   printf("\nLiberou: %d" , key);
}

//funcao para tratamento de mouse: cliques, movimentos e arrastos
void mouse(int button, int state, int wheel, int direction, int x, int y)
{
   mouseX = x; //guarda as coordenadas do mouse para exibir dentro da render()
   mouseY = y;

   printf("\nmouse %d %d %d %d %d %d", button, state, wheel, direction,  x, y);

   minhaCheckbox->mouse(button, state, x, y);
   meuBotao->mouse(button, state, x, y);

   meuSlider->mouse(button, state, x, y);

   //if (state == 0) { //clicou
   //    if( meuSlider->clicouSlider(x, y) ) {
   //        meuSlider->arrastando = true;
	  // }
   //}

   //if (state == 1) { //liberou
	  // meuSlider->arrastando = false;
   //}

   //if (meuSlider->arrastando) {
	  // meuSlider->atualizar(x);
   //}
   
}

int main(void)
{

   CV::init(&screenWidth, &screenHeight, "Thalisson Souza - GUI");

   meuBotao = new Botao(BOTAO_IMG_X, BOTAO_IMG_Y, BOTAO_IMG_LARGURA, BOTAO_IMG_ALTURA, "Mostrar Imagem", "Ocultar Imagem");
   meuSlider = new Slider(720, 650, 210);
   minhaCheckbox = new Checkbox(650, 635, "Checkbox");

   imagem1 = new Bmp(".\\images\\img4.bmp");
   imagem1->convertBGRtoRGB();

   CV::run();
}
