# 🔍 INDEXADOR DE ALTA PERFORMANCE - TABELA HASH EM C

Projeto da disciplina **Linguagem de Programação 1** **Avaliação:** AP1 N2 - Desafio Tabelas de Dispersão

Projeto desenvolvido em C utilizando tabela hash para indexação e busca textual em arquivos `.txt`.

---

## 🚀 Funcionalidades

* Indexação de palavras em arquivos texto
* Busca de termos
* Tratamento de colisões com encadeamento
* Busca ignorando letras maiúsculas e minúsculas
* Exibição do contexto da palavra encontrada
* Armazenamento de ocorrências usando offset com fseek

---

## 📂 Estrutura do Projeto

```text
BuscaHASH/
│
├── main.c
├── hash.c
├── hash.h
├── README.md
│
└── textos/
    ├── texto1.txt
    ├── texto2.txt
    └── texto3.txt

📥 Como fornecer os dados de entrada
Os arquivos .txt devem ser colocados dentro da pasta:

textos/

Exemplo: textos/texto1.txt

textos/texto2.txt

As palavras contidas nesses arquivos serão indexadas automaticamente pelo programa.


🛠️ Como compilar e executar
No terminal Linux:
Bash
gcc main.c hash.c -o main && ./main

Windows (MinGW)
Bash
gcc main.c hash.c -o main.exe && main.exe



Após executar o programa:

Digite 1

Informe a palavra desejada

O programa exibirá:

O nome do arquivo

O trecho onde a palavra aparece

💡 Observações > * A busca ignora diferenças entre letras maiúsculas e minúsculas.

Palavras com pontuação são tratadas corretamente.

Palavras com acento são diferenciadas.