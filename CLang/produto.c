#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "produto.h"

int inicializar_lista(ListaProdutos* lista) {
    lista->produto = NULL;
    lista->quantidade = 0;
    lista->tamanho = 0;

    return 1;
} 

static int elevai_minha_lista(ListaProdutos* lista) {
    if (lista->quantidade < lista->tamanho)
        return 1;

    size_t novo_tamanho = lista->tamanho == 0 ? 4 : lista->tamanho * 2;

    if (novo_tamanho > (size_t)-1 / sizeof(Produto))
        return 0;

    Produto* novo = realloc(lista->produto, novo_tamanho * sizeof(Produto));

    if (novo == NULL)
        return 0;

    lista->produto = novo;
    lista->tamanho = novo_tamanho;

    return 1;
}

int inserir_produto(ListaProdutos *lista) {
    if (!elevai_minha_lista(lista)) {
        fprintf(stderr, "Erro ao alocar memoria.\n");
        return 0;
    }

    Produto produto;

    printf("Nome: ");

    if (fgets(produto.nome, sizeof(produto.nome), stdin) == NULL)
        return 0;

    produto.nome[strcspn(produto.nome, "\n")] = '\0';

    if (strchr(produto.nome, '\0') == NULL)
        return 0;

    printf("Preco: ");

    if (scanf("%lf", &produto.preco) != 1 || produto.preco < 0) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}
        printf("Preco invalido.\n");
        return 0;
    }

    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}

    lista->produto[lista->quantidade] = produto;
    lista->quantidade++;

    return 1;
}

void listar_produtos(const ListaProdutos* lista) {
    for (size_t i = 0; i < lista->quantidade; i++) {
        printf("%zu. %s - R$ %.2f\n", i + 1, lista->produto[i].nome, lista->produto[i].preco);
    }

    if (lista->quantidade == 0)
        printf("Nenhum produto cadastrado.\n");
}

void exibir_mais_caro(const ListaProdutos* lista) {
    if (lista->quantidade == 0) {
        printf("Nenhuma produto cadastrado\n");
        return;
    }

    size_t indice = 0;

    for (size_t i = 1; i < lista->quantidade; i++) {
        if (lista->produto[i].preco > lista->produto[indice].preco)
            indice = i;
    }

    printf("Mais caro: %s - R$ %.2f\n", lista->produto[indice].nome, lista->produto[indice].preco);
}

void exibir_mais_barato(const ListaProdutos* lista) {
    if (lista->quantidade == 0) {
        printf("Nenhuma produto cadastrado\n");
        return;
    }

    size_t indice = 0;

    for (size_t i = 1; i < lista->quantidade; i++) {
        if (lista->produto[i].preco < lista->produto[indice].preco)
            indice = i;
    }

    printf("Mais barato: %s - R$ %.2f\n", lista->produto[indice].nome, lista->produto[indice].preco);
}

void liberar_lista(ListaProdutos *lista) {
    free(lista->produto);

    lista->produto = NULL;
    lista->quantidade = 0;
    lista->tamanho = 0;
}