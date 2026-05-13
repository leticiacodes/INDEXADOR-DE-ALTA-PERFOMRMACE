#ifndef __HASH__
    #define __HASH__

    #define TAM 1001

    typedef struct ocorrencia{
        char nome_arquivo[71];
        long offset;
        struct ocorrencia* prox;
    } Ocorrencia;

    typedef struct{
        char termo[51];
        Ocorrencia* lista;
    } RegistroIndice;

    typedef struct nohash {
        RegistroIndice registro;
        struct nohash* prox;
    }NoHash;
    
    
    void copiar_minusculo(char destino[], char origem[]);
    int funcao_hash_string(char str[]);
    void inicializar_tabela(NoHash* tabela[]);
    NoHash* criar(char termo[]);
    void inserir(NoHash* tabela[], char termo[]);
    NoHash* busca(NoHash* tabela[], char termo[]);
    Ocorrencia* criar_ocorrencia(char arquivo[], long offset);
    int ocorrencia_existe(Ocorrencia* lista, char arquivo[], long offset);
    void adicionar_ocorrencia(NoHash* no, char arquivo[], long offset);
    void limpar_pontuacao(char str[]);
    void indexar_arquivo(NoHash* tabela[], char nome_arquivo[]);
    void mostrar_contexto(char arquivo[],long offset);
    void pesquisar_termo(NoHash* tabela[]);
 

#endif