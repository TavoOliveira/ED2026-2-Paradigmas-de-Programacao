#ifndef PRODUTO_H
#define PRODUTO_H

#include <stddef.h>

typedef struct {
    char nome[100];
    double preco;
} Produto;

typedef struct {
    Produto* produto;
    size_t quantidade;
    size_t tamanho;
} ListaProdutos;

int inicializar_lista(ListaProdutos* lista);
int inserir_produto(ListaProdutos* lista);
void listar_produtos(const ListaProdutos* lista);
void exibir_mais_barato(const ListaProdutos* lista);
void exibir_mais_caro(const ListaProdutos* lista);
void liberar_lista(ListaProdutos* lista);

#endif
