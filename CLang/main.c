#include "produto.h"
#include <stdio.h>

int main() {
  ListaProdutos lista;

  inicializar_lista(&lista);

  int opcao;

  do {
    printf("\n=== Cadastro de Produtos ===\n");
    printf("1. Inserir produto\n");
    printf("2. Listar produtos\n");
    printf("3. Produto mais caro\n");
    printf("4. Produto mais barato\n");
    printf("0. Sair\n");
    printf("Opcao: ");

    if (scanf("%d", &opcao) != 1) {
      int c;
      while ((c = getchar()) != '\n' && c != EOF) {}
      opcao = -1;
      continue;
    }

    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}

    switch (opcao) {
    case 1:
      inserir_produto(&lista);
      break;
    case 2:
      listar_produtos(&lista);
      break;
    case 3:
        exibir_mais_caro(&lista);
        break;
    case 4:
        exibir_mais_barato(&lista);
        break;
    case 0:
      break;
    default:
      printf("Opcao invalida.\n");
    }
  } while (opcao != 0);

  liberar_lista(&lista);

  return 0;
}