#ifndef AVL_H
#define AVL_H

typedef struct No *ArvAVL;

ArvAVL *criaAVL();
void libera_AVL(ArvAVL *raiz);

int ehAVL(ArvAVL *raiz);
int altura_No(struct No *no);
int fatorBalanceamento(struct No *no);
int estaVaziaAVL(ArvAVL *raiz);
int buscarAltura_ArvAVL(ArvAVL *raiz, int valor);
int contarNosPorNivel(ArvAVL *raiz, int nivel);
void imprimirArvore(ArvAVL *raiz, int nivel);
int maiorValor(ArvAVL *raiz);
int nosDesbalanceados(ArvAVL *raiz);

void rotacaoLL(ArvAVL *desbalanc);
void rotacaoRR(ArvAVL *desbalanc);
void rotacaoLR(ArvAVL *desbalanc);
void rotacaoRL(ArvAVL *desbalanc);

int insercaoAVL(ArvAVL *raiz, int valor);
int remocaoAVL(ArvAVL *raiz, int valor);

#endif