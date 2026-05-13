#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include "hash.h"

void copiar_minusculo(char destino[], char origem[]){
    int i;

    for(i = 0; origem[i] != '\0'; i++){
        if(origem[i] >= 'A' && origem[i] <= 'Z'){
            destino[i] = origem[i] + 32;
        } else{
            destino[i] = origem[i];
        }
    }
    destino[i] = '\0';
}

int funcao_hash_string(char str[]){ 
    char aux[51];
    copiar_minusculo(aux, str);
    int tamanho = strlen(aux);
    unsigned int hash = 0; 

    for(int i = 0; i < tamanho; i++){
        hash += aux[i] * (i+1); 
    }
    return hash % TAM;
}

void inicializar_tabela(NoHash* tabela[]){
    for(int i = 0; i < TAM; i++){
        tabela[i] = NULL;
    }
}

NoHash* criar(char termo[]){
    NoHash* novo = (NoHash*) malloc(sizeof(NoHash));
    strcpy(novo->registro.termo, termo);
    novo->registro.lista = NULL;
    novo->prox = NULL;
    return novo;
}

void inserir(NoHash* tabela[], char termo[]){
   if(busca(tabela, termo) != NULL){
        return;
   }

    NoHash* novo = criar(termo); 
    int id = funcao_hash_string(termo);

    if(tabela[id] == NULL){
        tabela[id] = novo;
    } else{
        NoHash* p = tabela[id];
        while(p->prox != NULL){
            p = p->prox;
        }
        p->prox = novo;
    }
}


NoHash* busca(NoHash* tabela[], char termo[]){
    int id = funcao_hash_string(termo);
    NoHash* p = tabela[id];

    while(p != NULL){ 
        if(strcasecmp(p->registro.termo, termo) == 0){
            return p;
        }   
        p = p->prox;
    }
    return NULL;
}

Ocorrencia* criar_ocorrencia(char arquivo[], long offset){
    Ocorrencia* nova = (Ocorrencia*)malloc(sizeof(Ocorrencia));

    strcpy(nova->nome_arquivo, arquivo);
    nova->offset = offset;
    nova->prox = NULL;
    return nova;
}

int ocorrencia_existe(Ocorrencia* lista, char arquivo[], long offset){
    Ocorrencia* p = lista;
    
    while(p != NULL){
        if(strcmp(p->nome_arquivo,arquivo) == 0 && p->offset == offset){
            return 1;
        }
        p = p->prox;
    }
    return 0;
}

void adicionar_ocorrencia(NoHash* no, char arquivo[], long offset){
    if(ocorrencia_existe(no->registro.lista, arquivo, offset)){
        return;
    }

    Ocorrencia* nova = criar_ocorrencia(arquivo,offset);

    if(no->registro.lista == NULL){
        no->registro.lista = nova;
    } else{
        Ocorrencia* p = no->registro.lista;
        while(p->prox != NULL){
            p = p->prox;
        }
        p->prox = nova;
    }

}

void limpar_pontuacao(char str[]){
    int tamanho = strlen(str);
    while(tamanho > 0 && ispunct(str[tamanho -1])){
        str[tamanho - 1] = '\0';
        tamanho--;
    }
}

void indexar_arquivo(NoHash* tabela[], char nome_arquivo[]){
    FILE* fp = fopen(nome_arquivo,"r");

    if(!fp){
        printf("Erro ao abrir arquivo\n");
        return;
    }
    char palavra[51];

    while(fscanf(fp, "%50s", palavra) == 1){
        int tamanho_original = strlen(palavra);
        long pos = ftell(fp) - tamanho_original;
        limpar_pontuacao(palavra);

        if(strlen(palavra) >= 5){
            NoHash* achou = busca(tabela, palavra);

            if(achou == NULL){
                inserir(tabela, palavra);

                achou = busca(tabela, palavra);
            }
            adicionar_ocorrencia(achou, nome_arquivo, pos);
        }
    }
    fclose(fp);
}

void mostrar_contexto(char arquivo[],long offset){
    FILE* fp = fopen(arquivo, "r");

    if(!fp){
        printf("Erro ao abrir arquivo\n");
        return;
    }
    char trecho[51];
    
    if(offset > 20){
        fseek(fp, offset - 20, SEEK_SET);
    } else{
        fseek(fp, 0, SEEK_SET);
    }

    fread(trecho, 1, 50, fp);
    trecho[50] = '\0';
    printf("%s\n", trecho);
    fclose(fp);
}

void pesquisar_termo(NoHash* tabela[]){
    char termo[51];
    printf("Pesquise o termo: ");
    scanf("%50s", termo);

    limpar_pontuacao(termo);
    NoHash* achou = busca(tabela, termo);

    if(!achou){
        printf("Termo nao encontrado\n");
        return;
    }
    
    Ocorrencia* p = achou->registro.lista;

    while(p != NULL){
        printf("\nArquivo: %s\n",p->nome_arquivo);

        mostrar_contexto(p->nome_arquivo,p->offset);
        p = p->prox;
    }
}