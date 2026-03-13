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


#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:4996)

//largura e altura inicial da tela . Alteram com o redimensionamento de tela.
int screenWidth = 500, screenHeight = 500;


int opcao = 50;//variavel global para selecao do que sera exibido na canvas.
int mouseX, mouseY; //variaveis globais do mouse para poder exibir dentro da render().



// ATIVIDADE 1  Grafico f(x) = x^3 - 3x + 2

void desenharEixos(float centroY, float centroX) {
	CV::line(0, centroY, screenWidth, centroY);
	CV::line(centroX, 0, centroX, screenHeight);
}

float calcularFx(float x) {
	return powf(x, 3) - 3 * x + 2;
}

void desenharGraficoFx() {
	float metade = 2.0f;

	// centro da tela
	float centro_horizontal_x = screenWidth / metade;
	float centro_vertical_y = screenHeight / metade;
	float escala_do_grafico = 40.0f;

	CV::color(13);
	desenharEixos(centro_vertical_y, centro_horizontal_x);

	for (float xAtual = -7.0f; xAtual <= 7.0f; xAtual += 0.1f) {

		// calcular ponto atual em y a partir do x atual
		float yAtual = calcularFx(xAtual);

		// calcula o proximo x com base no x atual + um leve incremento -> dps calcula o proximo y a partir desse novo x
		float proximoX = xAtual + 0.1f;
		float proximoY = calcularFx(proximoX);

		// converte a coordenada do ponto atual de X e Y do plano cartesiano para pixel 
		float pixel_x_atual = centro_horizontal_x + xAtual * escala_do_grafico;
		float pixel_y_atual = centro_vertical_y + yAtual * escala_do_grafico;

		// converte o proximo ponto de X e Y do plano cartesiano para pixel
		float proximo_pixel_x = centro_horizontal_x + proximoX * escala_do_grafico;
		float proximo_pixel_y = centro_vertical_y + proximoY * escala_do_grafico;

		// desenha uma linha entre o ponto atual e o proximo ponto
		CV::line(pixel_x_atual, pixel_y_atual, proximo_pixel_x, proximo_pixel_y);
	}
}


// 2. Desenhar um tabuleiro de xadrez 8X8
void desenharTabuleiroXadrez() {

	//posicao inicial do tabuleiro
	float origemX = 100.0f;
	float origemY = 100.0f;

	// tamanho de cada quadrado do tabuleiro
	float tamanhoCasa = 40.0f;

	// linhas e colunas do tabuleiro
	int quantidadeLinhas = 8;
	int quantidadeColunas = 8;

	for (int linha = 0; linha < quantidadeLinhas; linha++) {
		for (int coluna = 0; coluna < quantidadeColunas; coluna++) {
			
			// ve o quanto a posição anda para horizontal ou vertical
			// origemX e origemY -> ponto onde começa o tabuleiro
			// ex: origem=100, tamanhoCasa=50, coluna=3 -> 100 + 3*40 = 250 -> anda para direita 150 pixels ( 100 - 250 = 150)
			float posicaoX = origemX + coluna * tamanhoCasa;    // coluna * tamanhoCasa -> anda para direita
			float posicaoY = origemY + linha * tamanhoCasa;		// linha * tamanhoCasa -> anda para baixo

			if ((linha + coluna) % 2 == 0) {
				CV::color(0); // preto
			}
			else {
				CV::color(13); // branco
			}

			//desenha a casa
			CV::rectFill(posicaoX, posicaoY, posicaoX + tamanhoCasa, posicaoY + tamanhoCasa);
		}
	}
}




// GUI
void desenharSlider() {
	float x = 100.0f;
	float y = 200.0f;

	float largura = 300.0f;
	float altura = 40.0f;

	CV::color(13);
	CV::rectFill(x, y, x + largura, y + altura);
	
	float larguraBotao = 10.0f;
	float alturaBotao = 30.0f;

	float posicaoBotao = x + largura * 0.5f;
	CV::color(1);
	CV::rectFill(posicaoBotao - larguraBotao / 2.0f, y - alturaBotao / 2.0f + altura / 2.0f,
		posicaoBotao + larguraBotao / 2.0f, y + alturaBotao / 2.0f + altura / 2.0f);

}


//funcao chamada continuamente. Deve-se controlar o que desenhar por meio de variaveis globais
//Todos os comandos para desenho na canvas devem ser chamados dentro da render().
//Deve-se manter essa função com poucas linhas de codigo.
void render() {

	// fundo escuro
	CV::clear(0.15f, 0.15f, 0.15f);

	if (opcao == '1') {
		desenharGraficoFx();
	}
	if (opcao == '2') {
		desenharTabuleiroXadrez();
	}
	if (opcao == '3') {
		desenharSlider();
	}

	Sleep(10); //nao eh controle de FPS. Somente um limitador de FPS.
}

//funcao chamada toda vez que uma tecla for pressionada.
void keyboard(int key)
{
	printf("\nTecla: %d", key);
	if (key < 200)
	{
		opcao = key;
	}

	switch (key)
	{
	case 27:
		exit(0);
		break;

	}
}

//funcao chamada toda vez que uma tecla for liberada
void keyboardUp(int key)
{
	printf("\nLiberou: %d", key);
}

//funcao para tratamento de mouse: cliques, movimentos e arrastos
void mouse(int button, int state, int wheel, int direction, int x, int y)
{
	mouseX = x; //guarda as coordenadas do mouse para exibir dentro da render()
	mouseY = y;

	printf("\nmouse %d %d %d %d %d %d", button, state, wheel, direction, x, y);

	if (state == 0){//clicou
		
	}


}

int main(void)
{
	CV::init(&screenWidth, &screenHeight, "Titulo da Janela: Canvas 2D - Pressione 1, 2, 3");
	CV::run();
}