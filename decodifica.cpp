#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <ctype.h>
#include <conio2.h>
#include "tadHuffman.h"

struct RegArquivo {
    char palavra[TC];
    char codHuffman[TC];
    int simbolo;
};

char* juntarStrings(char *destino, const char *origem) {
    int i = 0;
    int j = 0;
    
    while (destino[i] != '\0') {
        i++;
    }
    
    while (origem[j] != '\0') {
        destino[i] = origem[j];
        i++;
        j++;
    }
    
    destino[i] = '\0';
    return destino;
}

void construirRegistros(Registro **reg){
    struct RegArquivo auxArq;
    Registro auxLista; 
    
    FILE *ptrArq = fopen("registro.dat", "rb");
    if(ptrArq != NULL){
        while(fread(&auxArq, sizeof(struct RegArquivo), 1, ptrArq) == 1){
            strcpy(auxLista.palavra, auxArq.palavra);
            strcpy(auxLista.codHuffman, auxArq.codHuffman);
            auxLista.simbolo = auxArq.simbolo;
            auxLista.frequencia = 0; 
            
            inserirOrdenado(&*reg, auxLista);
        }
        fclose(ptrArq);
    }
}

void construirArvore(Tree **r, Registro *reg){
    Tree *aux, *aux2;
    int i;
    while(reg!=NULL){
        aux= *r;
        for(i= 0; i < strlen(reg->codHuffman); i++){
            if(*r==NULL){
                *r= criaNo(-1, -1);
                aux= *r;
            }
            if(i == (strlen(reg->codHuffman) - 1)){
                aux2= criaNo(reg->simbolo, 0);
                if(reg->codHuffman[i] == '0'){
                    aux->esq= aux2;
                }
                else{
                    aux->dir= aux2;
                }
            }
            if(reg->codHuffman[i]=='0'){
                if(aux->esq == NULL){
                    aux2= criaNo(-1, -1);
                    aux->esq= aux2;
                }
                aux= aux->esq;
            }
            else{
                if(aux->dir == NULL){
                    aux2= criaNo(-1, -1);
                    aux->dir= aux2;
                }
                aux= aux->dir;
            }
        }
        reg= reg->prox;
    }
}

void buscarSimbolo(Registro *reg, int simbolo, char *palavra){
    while(reg->simbolo != simbolo){
        reg= reg->prox;
    }
    strcpy(palavra, reg->palavra);
}

void decodificarArq(Tree *r, Registro *reg, char *frase){
    FILE * ptrArq = fopen("fraseCodificada.dat", "rb");
    Tree *aux = r;
    Byte B;
    char palavra[TC], stringByte[9];
    int i;
    
    while(fread(&B.info, sizeof(char), 1, ptrArq) == 1){
        
        sprintf(stringByte, "%d%d%d%d%d%d%d%d",
                B.b.b0, B.b.b1, B.b.b2, B.b.b3,
                B.b.b4, B.b.b5, B.b.b6, B.b.b7);

        i = 0;
        while(i < strlen(stringByte)){
            if(stringByte[i] == '0'){
                aux = aux->esq;
            }
            else{
                aux = aux->dir;
            }

            if(aux->simbolo != -1){
                buscarSimbolo(reg, aux->simbolo, palavra);
                juntarStrings(frase, palavra);
                aux = r;
            }

            i++;
        }
    }

    fclose(ptrArq);
}

void gotoxy(int x, int y)
{
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void textcolor(int cor)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), cor);
}

void cabecalho()
{
    textcolor(10);

    gotoxy(20, 1);
    printf("%c", 201);

    for(int i = 0; i < 35; i++)
        printf("%c", 205);

    printf("%c", 187);

    gotoxy(20, 2);
    printf("%c", 186);

    gotoxy(31, 2);
    printf("ARVORE DE HUFFMAN");

    gotoxy(56, 2);
    printf("%c", 186);

    gotoxy(20, 3);
    printf("%c", 200);

    for(int i = 0; i < 35; i++)
        printf("%c", 205);

    printf("%c", 188);

    textcolor(15);
}

int main(void)
{
    Tree *r = NULL;
    Registro *regs = NULL;
    char fraseDecodificada[TCG];

    strcpy(fraseDecodificada, "");

    system("cls");
    cabecalho();

    construirRegistros(&regs);
    construirArvore(&r, regs);

    gotoxy(0, 6);
    textcolor(14);
    printf("================ ARVORE RECONSTRUIDA ================\n\n");
    textcolor(15);
    exibeH(r);

    decodificarArq(r, regs, fraseDecodificada);

    textcolor(10);
    printf("\n\n================ FRASE DECODIFICADA ================\n\n");
    textcolor(15);

    printf("%s\n\n", fraseDecodificada);

    return 0;
}
