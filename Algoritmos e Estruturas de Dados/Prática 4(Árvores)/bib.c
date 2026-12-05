#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "bib.h"
// Definição do nó
struct No {
    int dado;
    struct No* esquerda;
    struct No* direita;
};

// Função para criar um novo nó
No* criarNo(int valor) {
    No* novo = (No*)malloc(sizeof(No));
    novo->dado = valor;
    novo->esquerda = NULL;
    novo->direita = NULL;
    return novo;
}

void preOrdem(No* raiz) {
    if(raiz == NULL) return;

    printf("%d ", raiz->dado);
    preOrdem(raiz->esquerda);
    preOrdem(raiz->direita);
}

void emOrdem(No *raiz) {
    if(raiz == NULL) return;

    emOrdem(raiz->esquerda);
    printf("%d ", raiz->dado);
    emOrdem(raiz->direita);
}

void posOrdem(No *raiz) {
    if(raiz == NULL) return;

    posOrdem(raiz->esquerda);
    posOrdem(raiz->direita);
    printf("%d ", raiz->dado);
}

int contarNos(No *raiz) {
    if(raiz == NULL) return 0;

    return 1 + contarNos(raiz->esquerda) + contarNos(raiz->direita);
}

int altura(No* raiz) {
    if(raiz == NULL) return -1;

    int he = 1 + altura(raiz->esquerda);
    int hd = 1 + altura(raiz->direita);

    return (he > hd) ? he:hd;            //se true, retorna o da esquerda, se false, retorna o da direita
}

int insercaoABB(No **raiz, int valor) {         //usar & na main para raiz
    if(raiz == NULL)
        return 0;
    
    No* novo = criarNo(valor);
    if(novo == NULL) 
        return 0;
    
    if(*raiz == NULL) {
        *raiz = novo;
        return 1;
    }

    No *pai = NULL;
    No *atual = *raiz;   //nós auxiliares

    while(atual != NULL) {
        pai = atual;
        if(valor == atual->dado) {
            free(novo);
            return 0;
        }
        if(valor > atual->dado)
            atual = atual->direita;
        else
            atual = atual->esquerda;
    }
    if(valor > pai->dado)
        pai->direita = novo;
    else
        pai->esquerda = novo;

    return 1;   //se chegou aqui, sucesso
}

bool buscarABB(No* raiz, int alvo) {
    if(raiz == NULL) return false;

    No *atual = raiz;
    while(atual != NULL) {
        if(atual->dado == alvo)
            return true;
        if(alvo > atual->dado)
            atual = atual->direita;
        else    
            atual = atual->esquerda;
    }

    return false;
}

void liberarArvore(No *raiz) {
    if(raiz == NULL)
        return;
    liberarArvore(raiz->esquerda);
    liberarArvore(raiz->direita);
    free(raiz);
}

No *menorValor(No *raiz) {
    if(raiz == NULL)
        return NULL;
    
    No *atual = raiz;
    while(atual->esquerda != NULL) {
        atual = atual->esquerda;
    }

    return atual;
}

int getValor(No *x) {
    if(x != NULL)
        return x->dado;
}

int remocaoABB(No **raiz, int alvo) {           //ao chamar na main, usar &: remocaoABB(&raiz, x);
    if(raiz == NULL) return 0;

    No *pai = NULL;
    No *atual = *raiz;
    while (atual != NULL) {
        if(atual->dado == alvo) 
            break;
        pai = atual;
        
        if(alvo > atual->dado)
            atual = atual->direita;
        else
            atual = atual->esquerda;
    }

    if(atual == NULL)
        return 0;
    
    No *substituto = NULL;
    
    if(atual->esquerda == NULL) {
        substituto = atual->direita;
    }

    else {
        No *paiSubstituto = atual;  //neste bloco e neste momento, atual era pai do substituto
        substituto = atual->esquerda;    //não pode ser NULL, pois o if anterior descarta isso
        //encontra o último nó à direita da sub-árvore da esquerda de atual
        while(substituto->direita != NULL) {
            paiSubstituto = substituto;
            substituto = substituto->direita;
        }
        //avalia se o while anterior andou alguma coisa, se andou, paiSubstituto é diferente do atual
        if(paiSubstituto != atual) {
            paiSubstituto->direita = substituto->esquerda;
            substituto->esquerda = atual->esquerda;
        }
        
        //o while tendo andado ou não, o substituto->direita deve receber o atual->direita, pois ele deve receber a subarvore direita de atual
        substituto->direita = atual->direita;
    }

    //aqui faço as devidas reconexões
    if(pai == NULL)
        (*raiz) = substituto;   //o nó removido era a própria raiz
    else if(pai->direita == atual)
        pai->direita = substituto;
    else
        pai->esquerda = substituto;
    
    free(atual);
    return 1;
}
