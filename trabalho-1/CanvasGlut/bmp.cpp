//*********************************************************
//
// classe para fazer o carregamento de arquivos no formato BMP
// Autor: Cesar Tadeu Pozzer
//        pozzer@inf.ufsm.br
//  Versao 03/2025
//
//**********************************************************

#include "Bmp.h"
#include <string.h>
#include "../../gl_canvas2d.h"

#define _CRT_SECURE_NO_WARNINGS
#pragma warning(disable:4996)

Bmp::Bmp(const char* fileName)
{
    width = height = 0;
    data = NULL;
    if (fileName != NULL && strlen(fileName) > 0)
    {
        load(fileName);
    }
    else
    {
        printf("Error: Invalid BMP filename");
    }
}

uchar* Bmp::getImage()
{
    return data;
}

int Bmp::getWidth(void)
{
    return width;
}

int Bmp::getHeight(void)
{
    return height;
}

void Bmp::convertBGRtoRGB()
{
    unsigned char tmp;
    if (data != NULL)
    {
        for (int y = 0; y < height; y++)
            for (int x = 0; x < width; x++)
            {
                int idx = y * bytesPerLine + x * 3;

                tmp = data[idx];
                data[idx] = data[idx + 2];
                data[idx + 2] = tmp;
            }
    }
}

void Bmp::render(float multiplicadorBrilho, bool tonsDeCinza, int rotacao)
{
    if (data == NULL) return;

    bool aplicarBrilho = (multiplicadorBrilho != 1.0f);

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            int idx = y * bytesPerLine + x * 3;

            // cores da imagem normal
            float r = data[idx] / 255.0f;
            float g = data[idx + 1] / 255.0f;
            float b = data[idx + 2] / 255.0f;

            // efeito do Slider (brilho)
            // multiplicar a cor pelo valor do slider para aumentar ou diminuir o brilho (< 1.0 mais escuro, > 1.0 mais claro)
            if (aplicarBrilho) {
                r *= multiplicadorBrilho;
                g *= multiplicadorBrilho;
                b *= multiplicadorBrilho;
            }
            

            // efeito do Checkbox (tons de cinza) BÔNUS!
			if (tonsDeCinza) aplicarTonsDeCinza(r, g, b);   
            
            CV::color(r, g, b);

			// limites das cores (entre 0 e 1)
            if (r > 1.0f) r = 1.0f;
            if (g > 1.0f) g = 1.0f;
            if (b > 1.0f) b = 1.0f;

            float xDestino, yDestino;
            calcularCoordenadaRotacao(x, y, xDestino, yDestino, rotacao);

            CV::point(xDestino, yDestino);
        }
    }
}


void Bmp::load(const char* fileName)
{
    FILE* fp = fopen(fileName, "rb");
    if (fp == NULL)
    {
        printf("\nErro ao abrir arquivo %s para leitura", fileName);
        return;
    }

    printf("\n\nCarregando arquivo %s", fileName);

    //le o HEADER componente a componente devido ao problema de alinhamento de bytes. Usando
    //o comando fread(header, sizeof(HEADER),1,fp) sao lidos 16 bytes ao inves de 14
    fread(&header.type, sizeof(unsigned short int), 1, fp);
    fread(&header.size, sizeof(unsigned int), 1, fp);
    fread(&header.reserved1, sizeof(unsigned short int), 1, fp);
    fread(&header.reserved2, sizeof(unsigned short int), 1, fp);
    fread(&header.offset, sizeof(unsigned int), 1, fp); //indica inicio do bloco de pixels

    //le o INFOHEADER componente a componente devido ao problema de alinhamento de bytes
    fread(&info.size, sizeof(unsigned int), 1, fp);
    fread(&info.width, sizeof(int), 1, fp);
    fread(&info.height, sizeof(int), 1, fp);
    fread(&info.planes, sizeof(unsigned short int), 1, fp);
    fread(&info.bits, sizeof(unsigned short int), 1, fp);
    fread(&info.compression, sizeof(unsigned int), 1, fp);
    fread(&info.imagesize, sizeof(unsigned int), 1, fp);
    fread(&info.xresolution, sizeof(int), 1, fp);
    fread(&info.yresolution, sizeof(int), 1, fp);
    fread(&info.ncolours, sizeof(unsigned int), 1, fp);
    fread(&info.impcolours, sizeof(unsigned int), 1, fp);

    width = info.width;
    height = info.height;
    bits = info.bits;
    bytesPerLine = (3 * (width + 1) / 4) * 4;
    imagesize = bytesPerLine * height;
    int delta = bytesPerLine - (3 * width);

    printf("\nImagem: %dx%d - Bits: %d", width, height, bits);
    printf("\nbytesPerLine: %d", bytesPerLine);
    printf("\nbytesPerLine: %d", width * 3);
    printf("\ndelta: %d", delta);
    printf("\nimagesize: %d %d", imagesize, info.imagesize);
    printf("\nimpcolours: %d", info.impcolours);

    //realiza diversas verificacoes de erro e compatibilidade
    if (header.type != 19778)
    {
        printf("\nError: Arquivo BMP invalido");
        getchar();
        exit(0);
    }

    if (width * height * 3 != imagesize)
    {
        printf("\nWarning: Arquivo BMP nao tem largura multipla de 4");
        //getchar();
    }

    if (info.compression != 0)
    {
        printf("\nError: Formato BMP comprimido nao suportado");
        getchar();
        return;
    }
    if (bits != 24)
    {
        printf("\nError: Formato BMP com %d bits/pixel nao suportado", bits);
        getchar();
        return;
    }

    if (info.planes != 1)
    {
        printf("\nError: Numero de Planes nao suportado: %d", info.planes);
        getchar();
        return;
    }

    data = new unsigned char[imagesize];
    fseek(fp, header.offset, SEEK_SET);
    fread(data, sizeof(unsigned char), imagesize, fp);

    fclose(fp);
}



// novas funções

void Bmp::aplicarBrilho(float& r, float& g, float& b, float multiplicadorBrilho) {
    r *= multiplicadorBrilho;
    g *= multiplicadorBrilho;
    b *= multiplicadorBrilho;
}


void Bmp::aplicarTonsDeCinza(float& r, float& g, float& b) {
    float cinza = (r * 0.299f) + (g * 0.587f) + (b * 0.114f);
    r = cinza;
    g = cinza;
    b = cinza;
}

void Bmp::calcularCoordenadaRotacao(int xOriginal, int yOriginal, float& xDestino, float& yDestino, int rotacao) {
    if (rotacao == 0) {
        xDestino = xOriginal;
        yDestino = yOriginal;
    }
    else if (rotacao == 1) { // 90 graus
        xDestino = height - 1 - yOriginal;
        yDestino = xOriginal;
    }
    else if (rotacao == 2) { // 180 graus
        xDestino = width - 1 - xOriginal;
        yDestino = height - 1 - yOriginal;
    }
    else if (rotacao == 3) { // 270 graus
        xDestino = yOriginal;
        yDestino = width - 1 - xOriginal;
    }
}