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

int buscarAltura_ArvAVL(ArvAVL *raiz, int valor) {
    if(raiz == NULL || *raiz == NULL)
        return -1;
    struct No *atual;   
    atual = *raiz;
    
    while(atual != NULL) {
        if(atual->info == valor)
            return atual->altura;
        if(valor < atual->info)
            atual = atual->esq;
        else
            atual = atual->dir;
    }
}

int ehABB(ArvAVL *raiz) {
    if(raiz == NULL)  return 0;
    if(*raiz == NULL) return 1;

    if((*raiz)->info < (*raiz)->dir->info && (*raiz)->info > (*raiz)->esq->info && ehABB((*raiz)->dir) && ehABB((*raiz)->esq));
}

int ehAVL(ArvAVL *raiz) {
    if(raiz == NULL)  return 0;
    if(*raiz == NULL) return 1;

    if(!ehABB(raiz))  return 0;

    if(fatorBalanceamento(raiz) > 1) return 0;

    return ehAVL(&((*raiz)->esq)) && ehAVL(&((*raiz)->dir));
}

void imprimirArvore(ArvAVL *raiz, int nivel) {
    if(raiz == NULL || *raiz == NULL) return;

    imprimirArvore(&((*raiz)->dir), nivel+1);

    for(int i=0; i<nivel; i++) {
        printf("    ");
    }
    printf("%d", (*raiz)->info);

    imprimirArvore(&((*raiz)->esq), nivel+1);

}

int contarNosPorNivel(ArvAVL *raiz, int nivel){
 //usar o parâmetro nivel como uma contagem regressiva de passos a partir da raiz até chegar na profundidade desejada
    if(raiz == NULL || *raiz == NULL) return  0;

    if(nivel == 0) return 1;

    return contarNosPorNivel(&((*raiz)->esq), nivel-1) + contarNosPorNivel(&((*raiz)->dir), nivel-1);
}

int maiorValor(ArvAVL *raiz) {
    if(raiz == NULL || *raiz == NULL) return -1;

    struct No* atual;
    atual = *raiz;

    while(atual->dir != NULL) {
        atual = atual->dir;
    }

    return atual->dir->info;
}

int nosDesbalanceados(ArvAVL *raiz){
    if(raiz == NULL || *raiz == NULL) return 0;

    if(fatorBalanceamento(&(*raiz)) > 1) return 1 + nosDesbalanceados(&((*raiz)->dir)) + nosDesbalanceados(&((*raiz)->esq));

    return 0 + nosDesbalanceados(&((*raiz)->dir)) + nosDesbalanceados(&((*raiz)->esq));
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

int insercaoAVL(ArvAVL *raiz, int valor) {
    if(*raiz == NULL) {
        struct No *novo;
        novo = (struct NO*)malloc(sizeof(struct No));
        if(novo == NULL)
            return 0;

        novo->info = valor;
        novo->altura = 0;
        novo->esq = NULL;
        novo->dir = NULL;
        *raiz = novo;
        return 1;
    }
    int res;

    struct No *atual = *raiz;
    if(valor < atual->info) {
        if((res = insercaoAVL(&((*raiz)->esq), valor)) == 1) {
            if(fatorBalanceamento(&(*raiz)) > 1) {
                if(valor < (*raiz)->esq->info)
                    rotacaoLL(raiz);
                else
                    rotacaoLR(raiz);
            }
        }
    }
    else {
        if((res = insercaoAVL(&((*raiz)->dir), valor)) == 1) {
            if(fatorBalanceamento(&(*raiz)) > 1) {
                if(valor > (*raiz)->dir->info)
                    rotacaoRR(raiz);
                else
                    rotacaoRL(raiz);
            }
        }

        else {
            printf("Valor duplicado!\n");
            return 0;
        }
    }

    atual->altura = maior(altura_No(atual->esq), altura_No(atual->dir)) + 1;
    return res;
}

int remocaoAVL(ArvAVL *raiz, int valor) {
    if(*raiz == NULL) {
        printf("Valor nao existe!\n");
        return 0;
    }
    int res;
    if(valor < (*raiz)->info) {
        if((res = remocaoAVL((&(*raiz)->esq), valor)) == 1) {
            if(fatorBalanceamento(&(*raiz)) > 1) {
                if(valor < (*raiz)->esq->info)
                    rotacaoRR(raiz);    //contrario da inserção
                else    
                    rotacaoRL(raiz);
            }
        }
    }
    else {
        if((res = remocaoAVL(&((*raiz)->dir), valor)) == 1) {
            if(fatorBalanceamento(&(*raiz)) > 1) {
                if(valor > &(*raiz)->dir->info)
                    rotacaoLL(raiz);
                else    
                    rotacaoLR(raiz);
            }
        }
    }

    if((*raiz)->info == valor) {
        if((*raiz)->dir == NULL || (*raiz)->esq == NULL) {
            struct No *noVelho = *raiz;
            if((*raiz)->esq != NULL)
                *raiz = (*raiz)->esq;
            else
                *raiz = (*raiz)->dir;

            free(noVelho);
        }
        else {
            struct No *temp = procuraMenor(&((*raiz)->dir));
            (*raiz)->info = temp->info;     //susbstituindo o valor da raiz pelo menor da sub-árvore da direita
            remocaoAVL(&((*raiz)->dir), temp->info);        //irá remover o nó folha encontrado (menor da sub da direita)
            if(fatorBalanceamento(&(*raiz)) > 1) {
                if(fatorBalanceamento(&(*raiz)->esq) > 0)
                    rotacaoLL(raiz);
                else
                    rotacaoLR(raiz);
            }
        }
        return res;
    }
    return 1;
}

struct No *procuraMenor(ArvAVL *raiz) {         //auxiliar para o caso de nó com dois filhos na remoção
    if(*raiz == NULL)
        return NULL;
    struct No *no1 = *raiz;
    struct No *no2 = *raiz;
    while(no2 != NULL) {
        no1 = no2;
        no2 = no2->esq;
    }
    return no1;
}
