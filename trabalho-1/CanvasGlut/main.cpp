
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

#include "UI_manager.h"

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
Bmp* imagem1;
float posImagemX = 200.0f;
float posImagemY = 200.0f;
bool arrastandoImagem = false;
float arrastoX = 0.0f;
float arrastoY = 0.0f;

Retangulo* meuRetangulo;
Botao* botaoRetangulo;

UI_manager ui_manager;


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


	if (botaoImagem->ativo && imagem1 != NULL) {
        //float centroX = (screenWidth - imagem1->getWidth()) / 2.0f;
        //float centroY = (screenHeight - imagem1->getHeight()) / 2.0f;
        CV::translate(posImagemX, posImagemY);

        imagem1->render();

		CV::translate(0, 0);
	}


	if (botaoRetangulo->ativo && meuRetangulo != NULL) {
		meuRetangulo->desenha();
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

   // componentes processam seus próprios mouses cliques
   ui_manager.tratarMouse(button, state, x, y);

   if (meuRetangulo != NULL) {
	   meuRetangulo->tratarCliqueMouse(button, state, x, y, botaoRetangulo->ativo);
   }

   if (button == 0 && state == 0) {
	   if(botaoImagem->ativo && imagem1 != NULL){
		   // Verifica se o clique do mouse foi DENTRO da área da imagem
		   if (x >= posImagemX && x <= posImagemX + imagem1->getWidth() &&
			   y >= posImagemY && y <= posImagemY + imagem1->getHeight()) {

			   arrastandoImagem = true; // Inicia o arrasto

			   // Calcula a distância do clique para a origem (ponta) da imagem
			   arrastoX = x - posImagemX;
			   arrastoY = y - posImagemY;
		   }
	   }
   }

   // soltou clique 
   if (button == 0 && state == 1) {
	   arrastandoImagem = false;
   }
	   // movendo mouse
	   if (button == -2) {
		   // Se a flag de arrasto for verdadeira, move a imagem
		   if (arrastandoImagem == true) {
			   posImagemX = x - arrastoX;
			   posImagemY = y - arrastoY;

			   if (posImagemX < 0) {
				   posImagemX = 0; 
			   }
			   if (posImagemX > screenWidth - imagem1->getWidth()) {
				   posImagemX = screenWidth - imagem1->getWidth(); // Bateu na direita
			   }

			   if (posImagemY < 150) {
				   posImagemY = 150; // Bateu em baixo
			   }
			   if (posImagemY > 600 - imagem1->getHeight()) {
				   posImagemY = 600 - imagem1->getHeight(); // bateu em cima
			   }
		   }
	   }
   
   
}

int main(void)
{
   CV::init(&screenWidth, &screenHeight, "Thalisson Souza - GUI");

   botaoImagem = new Botao(BOTAO_IMG_X, BOTAO_IMG_Y, BOTAO_IMG_LARGURA, BOTAO_IMG_ALTURA, "Mostrar Imagem", "Ocultar Imagem");
   botaoRetangulo = new Botao(BOTAO_RET_X, BOTAO_RET_Y, BOTAO_RET_LARGURA, BOTAO_RET_ALTURA, "desenhar retangulo: OFF", "desenhar retangulo: ON");
   meuSlider = new Slider(720, 650, 210);
   minhaCheckbox = new Checkbox(650, 635, "Checkbox");

   ui_manager.adicionarComponente(botaoImagem);
   ui_manager.adicionarComponente(botaoRetangulo);
   ui_manager.adicionarComponente(meuSlider);
   ui_manager.adicionarComponente(minhaCheckbox);

   meuRetangulo = new Retangulo(-1, -1, -1, -1);

   imagem1 = new Bmp(".\\images\\img4.bmp");
   imagem1->convertBGRtoRGB();

   CV::run();
}
