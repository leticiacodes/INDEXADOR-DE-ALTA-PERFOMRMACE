#include <stdio.h>
#include "hash.h"

int main(){
    NoHash* tabela[TAM];
    inicializar_tabela(tabela);
    indexar_arquivo(tabela, "textos/texto1.txt");
    indexar_arquivo(tabela, "textos/texto2.txt");
    indexar_arquivo(tabela, "textos/texto3.txt");

    int op;

    do{
        pesquisar_termo(tabela);
        printf("\n1 - Pesquisa: \n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &op);
    }while(op != 0);

    return 0;
}