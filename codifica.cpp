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

void transformarMinusculo(char *str) {
    int i = 0;
    while (str[i] != '\0') {
        str[i] = tolower((unsigned char)str[i]);
        i++;
    }
}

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


void limpaPalavra(char *palavra)
{
	char aux[TC];
	int i = 0, j = 0;
	strcpy(aux, "");
	while (i < strlen(palavra))
	{
		if (palavra[i] == ',' || palavra[i] == '.' || palavra[i] == '?' || palavra[i] == '/' || palavra[i] == '!' || palavra[i] == '#')
		{
			i++;
		}
		else
		{
			aux[j++] = palavra[i];
		}
		i++;
	}
	aux[j] = '\0';
	strcpy(palavra, aux);
}

void leFrase(Registro **R, char *frase)
{
	int i = 0, posLetra;
	char palavra[TC], letra;

	while (i < strlen(frase))
	{
		posLetra = 0;
		strcpy(palavra, "");
		letra = frase[i];
		while (i < strlen(frase) && letra != ' ')
		{
			palavra[posLetra++] = letra;
			letra = frase[++i];
		}
		palavra[posLetra] = '\0';
		limpaPalavra(palavra);
		insereRegistro(&*R, palavra);
		if (letra == ' ')
			insereRegistro(&*R, " ");
		i++;
	}
}

void gerarFloresta(Floresta **F, Registro *regs)
{
	int i = 0;
	Tree *no;
	while (regs != NULL)
	{
		no = criaNo(i, regs->frequencia);
		insereFloresta(&(*F), no);
		regs->simbolo = i++;
		regs = regs->prox;
	}
}

void gerarArvore(Tree **t, Floresta *f){
	Tree *aux, *aux2, *juntar;
	while(f->prox != NULL){
		aux= excluirFloresta(&f);
		aux2= excluirFloresta(&f);
		juntar = criaNo(-1, aux->frequencia + aux2->frequencia);
		juntar->esq= aux;
		juntar->dir= aux2;
		insereFloresta(&f, juntar);
	}
	*t= f->no;
}

void atribuirCodigo(Registro *R, int simbolo, char cod[]){
	while(R->simbolo != simbolo){
		R= R->prox;
	}
	strcpy(R->codHuffman, cod);
}

void criaCodigo(Registro **R, Tree *raiz, char cod[]){
	char codEsq[TC], codDir[TC];
	if(raiz!=NULL){
		if(raiz->esq == NULL && raiz->dir == NULL){
			atribuirCodigo(*R, raiz->simbolo, cod);
		}
		else{
			strcpy(codEsq, cod);
			criaCodigo(&(*R), raiz->esq, juntarStrings(codEsq, "0")); 
			strcpy(codDir, cod);
			criaCodigo(&(*R), raiz->dir, juntarStrings(codDir, "1")); 
		}
	}
}

void criaArqBin(Registro *R){
    FILE *ptrArq = fopen("registro.dat", "wb");
    struct RegArquivo temp;
    
    while(R != NULL){
        strcpy(temp.palavra, R->palavra);
        strcpy(temp.codHuffman, R->codHuffman);
        temp.simbolo = R->simbolo;
        
        fwrite(&temp, sizeof(struct RegArquivo), 1, ptrArq);
        R = R->prox;
    }
    fclose(ptrArq);
}

void buscarCodigo(Registro *R, char palavra[], char codigoSaida[]){
    while(R != NULL && stricmp(R->palavra, palavra) != 0){
        R = R->prox;
    }
    if(R != NULL){
        strcpy(codigoSaida, R->codHuffman);
    }
}

void criaArqCodificado(Registro *reg, char frase[]){
    char letra, palavra[TC], codigo[TC];
    char superString[10000] = ""; 
    int i = 0, posLetra;

    while(i < strlen(frase)){
        posLetra = 0;
        strcpy(palavra, "");
        letra = frase[i];
        while(i < strlen(frase) && letra != ' '){
            palavra[posLetra++] = letra;
            letra = frase[++i];
        }
        palavra[posLetra] = '\0';
        limpaPalavra(palavra);

        buscarCodigo(reg, palavra, codigo);
        juntarStrings(superString, codigo); 
        if(letra == ' '){
            buscarCodigo(reg, " ", codigo);
            juntarStrings(superString, codigo); 
        }
        i++;
    }

    while(strlen(superString) % 8 != 0){
        juntarStrings(superString, "0"); 
    }

    FILE *ptrArq = fopen("fraseCodificada.dat", "wb");
    Byte B;
    for(int j = 0; j < strlen(superString); j += 8){

        B.b.b0 = superString[j] - '0';
        B.b.b1 = superString[j+1] - '0';
        B.b.b2 = superString[j+2] - '0';
        B.b.b3 = superString[j+3] - '0';
        B.b.b4 = superString[j+4] - '0';
        B.b.b5 = superString[j+5] - '0';
        B.b.b6 = superString[j+6] - '0';
        B.b.b7 = superString[j+7] - '0';
        
        fwrite(&B.info, sizeof(char), 1, ptrArq);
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
    Tree *tree = NULL;
    Floresta *floresta = NULL;
    Registro *regs = NULL;

    char textoGiganteTreino[TCG];
    char fraseParaCodificar[TCG];

    system("cls");
    cabecalho();

    remove("fraseCodificada.dat");
    remove("registro.dat");

	strcpy(textoGiganteTreino, "Amar e sonhar, sonhar e viver, viver e curtir, curtir e amar. Cada um tera uma escolha, cada um fara a escolha, cada um escolhe a sua escolha. Levaremos um tempo para crescer, levaremos um tempo para amadurecer, levaremos um tempo para entender, levaremos um tempo para envelhecer, levaremos um tempo para morrer.");    strcpy(fraseParaCodificar, "cada um tera uma escolha");

    transformarMinusculo(textoGiganteTreino);
    transformarMinusculo(fraseParaCodificar);

    leFrase(&regs, textoGiganteTreino);

    gerarFloresta(&floresta, regs);
    gerarArvore(&tree, floresta);
    criaCodigo(&regs, tree, "");

    gotoxy(0, 6);
    textcolor(11);
    printf("================ REGISTROS ================\n\n");
    textcolor(15);
    exibirRegistro(regs);

    textcolor(14);
    printf("\n\n================ ARVORE DE HUFFMAN ================\n\n");
    textcolor(15);
    exibeH(tree);

    criaArqCodificado(regs, fraseParaCodificar);
    criaArqBin(regs);

    textcolor(10);
    printf("\n\n================ ARQUIVOS GERADOS COM SUCESSO ================\n\n");
    printf("registro.dat criado com sucesso!\n");
    printf("fraseCodificada.dat criado com sucesso!\n");
    textcolor(15);

    return 0;
}
