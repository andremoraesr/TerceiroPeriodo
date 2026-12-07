#include <stdio.h>
#include <stdlib.h>
#include "AVL.h"

struct No {
    int altura, info;
    struct No *esq;
    struct No *dir;
};

ArvAVL *criaAVL() {
    ArvAVL *raiz = (ArvAVL*)malloc(sizeof(ArvAVL));
    if(raiz != NULL)
        *raiz = NULL;
    return raiz; 
}

void libera_No(ArvAVL raiz) {
    if(raiz == NULL)
        return;
    libera_No(raiz->dir);
    libera_No(raiz->esq);
    free(raiz);
    raiz = NULL;    
}

void libera_AVL(ArvAVL *raiz) {
    if(raiz == NULL)
        return;
    libera_No(*raiz);
    free(raiz);
}

int altura_No(struct No *no) {
    if(no == NULL) {
        return -1;
    }
    return no->altura;
}

int fatorBalanceamento(struct No *no) {
    return labs(altura_No(no->esq) - altura_No(no->dir));
}

int maior(int x, int y) {
    if(x > y)
        return x;
    return y;
}

int estaVaziaAVL(ArvAVL *raiz) {
    if(raiz == NULL)
        return 1;
    if(*raiz == NULL) 
        return 1;
    return 0;
}

void rotacaoLL(ArvAVL *desbalanc) {
    struct No *B;
    B = (*desbalanc)->esq;
    (*desbalanc)->esq = B->dir;
    B->dir = (*desbalanc);
    
    (*desbalanc)->altura = maior(altura_No((*desbalanc)->dir), altura_No((*desbalanc)->esq)) + 1;
    B->altura = maior(altura_No(B->esq), (*desbalanc)->altura) + 1;

    *desbalanc = B;
}

void rotacaoRR(ArvAVL *desbalanc) {
    struct No *B;
    (*desbalanc)->dir = B->esq;
    B->esq = (*desbalanc);

    (*desbalanc)->altura = maior(altura_No((*desbalanc)->dir), altura_No((*desbalanc)->esq)) + 1;
    B->altura = maior(altura_No(B->dir), (*desbalanc)->altura) + 1;

    *desbalanc = B;
}

void rotacaoLR(ArvAVL *desbalanc) {
    rotacaoRR(&(*desbalanc)->esq);
    rotacaoLL(desbalanc);

}

void rotacaoRL(ArvAVL *desbalanc) {
    rotacaoLL(&(*desbalanc)->dir);
    rotacaoRR(desbalanc);
}
