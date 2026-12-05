#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "bib.h"

int main() {
    No *raiz = NULL;

    //Teste de Inserção
    int valores[] = {50, 30, 70, 20, 40, 60, 80};
    int n = sizeof(valores) / sizeof(valores[0]);

    for (int i = 0; i < n; i++) {
        insercaoABB(&raiz, valores[i]);
    }

    //Teste dos Percursos
    printf("Pre-ordem: ");
    preOrdem(raiz);
    printf("\n");

    printf("Em-ordem:  ");
    emOrdem(raiz);
    printf("\n");

    printf("Pos-ordem: ");
    posOrdem(raiz);
    printf("\n\n");

    //Teste de Informações da Árvore
    printf("Total de nos: %d\n", contarNos(raiz));
    printf("Altura da arvore: %d\n", altura(raiz));

    int menor = getValor(menorValor(raiz));
    printf("Menor valor: %d\n\n", menor);

    //Teste de Busca
    int busca1 = 40, busca2 = 99;
    printf("Buscar %d: %s\n", busca1, buscarABB(raiz, busca1) ? "Encontrado" : "Nao encontrado");
    printf("Buscar %d: %s\n\n", busca2, buscarABB(raiz, busca2) ? "Encontrado" : "Nao encontrado");

    //Teste de Remoção (cobrindo os 3 casos)
    printf("Removendo 20 (no folha)... %s\n", remocaoABB(&raiz, 20) ? "OK" : "Falhou");
    printf("Removendo 30 (1 filho)...  %s\n", remocaoABB(&raiz, 30) ? "OK" : "Falhou");
    printf("Removendo 50 (2 filhos/raiz)... %s\n", remocaoABB(&raiz, 50) ? "OK" : "Falhou");

    printf("\nEm-ordem apos remocoes: ");
    emOrdem(raiz);
    printf("\nTotal de nos apos remocoes: %d\n", contarNos(raiz));

    //Liberação de Memória
    liberarArvore(raiz);
    raiz = NULL;

    return 0;
}