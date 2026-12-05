#ifndef BIB_H
#define BIB_H

    typedef struct No No;

    No* criarNo(int valor);

    void preOrdem(No* raiz);
    void emOrdem(No *raiz);
    void posOrdem(No *raiz);

    int contarNos(No *raiz);
    int altura(No* raiz);
    No *menorValor(No *raiz);
    int getValor(No *x);

    int insercaoABB(No **raiz, int valor);
    int remocaoABB(No **raiz, int alvo);
    bool buscarABB(No* raiz, int alvo);

    void liberarArvore(No *raiz);

#endif