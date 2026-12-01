/*
 * Trabalho Final - Structs
 * Tema: Sistema de Biblioteca
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARQUIVO "biblioteca.dat"
#define CAPACIDADE_INICIAL 4

/* ===================== ESTRUTURAS ===================== */

typedef struct {
    int dia;
    int mes;
    int ano;
} Data;

typedef struct {
    int codigo;
    char titulo[100];
    char autor[60];
    int anoPublicacao;
    int quantidade;
    Data dataCadastro;   /* struct dentro de struct */
} Livro;

typedef struct {
    Livro *livros;       /* vetor alocado dinamicamente */
    int total;           /* quantidade de livros cadastrados */
    int capacidade;      /* espaco alocado no vetor */
    int proximoCodigo;   /* codigo automatico para novos livros */
} Acervo;

/* ===================== PROTOTIPOS ===================== */

void limparBuffer(void);
void lerTexto(const char *msg, char *destino, int tamanho);
int lerInteiro(const char *msg);
void lerData(const char *msg, Data *d);

void inicializarAcervo(Acervo *a);
void liberarAcervo(Acervo *a);
int garantirCapacidade(Acervo *a);
int buscarIndice(const Acervo *a, int codigo);

void exibirLivro(const Livro *l);
void cadastrarLivro(Acervo *a);
void listarLivros(const Acervo *a);
void consultarLivro(const Acervo *a);
void alterarLivro(Acervo *a);
void excluirLivro(Acervo *a);

int salvarArquivo(const Acervo *a);
int carregarArquivo(Acervo *a);

/* ===================== FUNCOES AUXILIARES ===================== */

void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void lerTexto(const char *msg, char *destino, int tamanho) {
    printf("%s", msg);
    if (fgets(destino, tamanho, stdin) == NULL) {
        destino[0] = '\0';
        return;
    }
    /* remove o '\n' do final ou limpa o que sobrou no buffer */
    size_t len = strlen(destino);
    if (len > 0 && destino[len - 1] == '\n')
        destino[len - 1] = '\0';
    else
        limparBuffer();
}

int lerInteiro(const char *msg) {
    int valor;
    printf("%s", msg);
    while (scanf("%d", &valor) != 1) {
        limparBuffer();
        printf("Valor invalido! %s", msg);
    }
    limparBuffer();
    return valor;
}

void lerData(const char *msg, Data *d) {
    printf("%s (dd mm aaaa): ", msg);
    while (scanf("%d %d %d", &d->dia, &d->mes, &d->ano) != 3 ||
           d->dia < 1 || d->dia > 31 || d->mes < 1 || d->mes > 12 || d->ano < 1) {
        limparBuffer();
        printf("Data invalida! Digite novamente (dd mm aaaa): ");
    }
    limparBuffer();
}

/* ===================== GERENCIAMENTO DO ACERVO ===================== */

void inicializarAcervo(Acervo *a) {
    a->capacidade = CAPACIDADE_INICIAL;
    a->total = 0;
    a->proximoCodigo = 1;
    a->livros = (Livro *) malloc(a->capacidade * sizeof(Livro));
    if (a->livros == NULL) {
        printf("Erro: memoria insuficiente!\n");
        exit(1);
    }
}

void liberarAcervo(Acervo *a) {
    free(a->livros);
    a->livros = NULL;
    a->total = 0;
    a->capacidade = 0;
}

/* Dobra o tamanho do vetor com realloc quando ele estiver cheio */
int garantirCapacidade(Acervo *a) {
    if (a->total < a->capacidade)
        return 1;

    int novaCapacidade = a->capacidade * 2;
    Livro *novo = (Livro *) realloc(a->livros, novaCapacidade * sizeof(Livro));
    if (novo == NULL) {
        printf("Erro: nao foi possivel aumentar a memoria!\n");
        return 0;
    }
    a->livros = novo;
    a->capacidade = novaCapacidade;
    return 1;
}

/* Retorna a posicao do livro no vetor ou -1 se nao encontrar */
int buscarIndice(const Acervo *a, int codigo) {
    for (int i = 0; i < a->total; i++) {
        if (a->livros[i].codigo == codigo)
            return i;
    }
    return -1;
}

/* ===================== FUNCIONALIDADES ===================== */

void exibirLivro(const Livro *l) {
    printf("--------------------------------------------\n");
    printf("Codigo.........: %d\n", l->codigo);
    printf("Titulo.........: %s\n", l->titulo);
    printf("Autor..........: %s\n", l->autor);
    printf("Ano publicacao.: %d\n", l->anoPublicacao);
    printf("Quantidade.....: %d\n", l->quantidade);
    printf("Data cadastro..: %02d/%02d/%04d\n",
           l->dataCadastro.dia, l->dataCadastro.mes, l->dataCadastro.ano);
}

void cadastrarLivro(Acervo *a) {
    if (!garantirCapacidade(a))
        return;

    Livro *novo = &a->livros[a->total];   /* ponteiro para a proxima posicao livre */

    printf("\n=== CADASTRAR LIVRO ===\n");
    novo->codigo = a->proximoCodigo;
    printf("Codigo gerado: %d\n", novo->codigo);
    lerTexto("Titulo: ", novo->titulo, sizeof(novo->titulo));
    lerTexto("Autor: ", novo->autor, sizeof(novo->autor));
    novo->anoPublicacao = lerInteiro("Ano de publicacao: ");
    do {
        novo->quantidade = lerInteiro("Quantidade de exemplares: ");
        if (novo->quantidade < 0) printf("A quantidade nao pode ser negativa.\n");
    } while (novo->quantidade < 0);
    lerData("Data de cadastro", &novo->dataCadastro);

    a->total++;
    a->proximoCodigo++;
    printf("Livro cadastrado com sucesso!\n");
}

void listarLivros(const Acervo *a) {
    printf("\n=== LISTA DE LIVROS (%d) ===\n", a->total);
    if (a->total == 0) {
        printf("Nenhum livro cadastrado.\n");
        return;
    }
    for (int i = 0; i < a->total; i++)
        exibirLivro(&a->livros[i]);
    printf("--------------------------------------------\n");
}

void consultarLivro(const Acervo *a) {
    printf("\n=== CONSULTAR LIVRO ===\n");
    int codigo = lerInteiro("Informe o codigo do livro: ");
    int pos = buscarIndice(a, codigo);
    if (pos == -1) {
        printf("Livro com codigo %d nao encontrado.\n", codigo);
        return;
    }
    exibirLivro(&a->livros[pos]);
    printf("--------------------------------------------\n");
}

void alterarLivro(Acervo *a) {
    printf("\n=== ALTERAR LIVRO ===\n");
    int codigo = lerInteiro("Informe o codigo do livro: ");
    int pos = buscarIndice(a, codigo);
    if (pos == -1) {
        printf("Livro com codigo %d nao encontrado.\n", codigo);
        return;
    }

    Livro *l = &a->livros[pos];
    int opcao;
    do {
        exibirLivro(l);
        printf("\nO que deseja alterar?\n");
        printf("1 - Titulo\n2 - Autor\n3 - Ano de publicacao\n");
        printf("4 - Quantidade\n5 - Data de cadastro\n0 - Concluir\n");
        opcao = lerInteiro("Opcao: ");

        switch (opcao) {
            case 1: lerTexto("Novo titulo: ", l->titulo, sizeof(l->titulo)); break;
            case 2: lerTexto("Novo autor: ", l->autor, sizeof(l->autor)); break;
            case 3: l->anoPublicacao = lerInteiro("Novo ano: "); break;
            case 4:
                do {
                    l->quantidade = lerInteiro("Nova quantidade: ");
                } while (l->quantidade < 0);
                break;
            case 5: lerData("Nova data de cadastro", &l->dataCadastro); break;
            case 0: printf("Alteracoes concluidas.\n"); break;
            default: printf("Opcao invalida!\n");
        }
    } while (opcao != 0);
}

void excluirLivro(Acervo *a) {
    printf("\n=== EXCLUIR LIVRO ===\n");
    int codigo = lerInteiro("Informe o codigo do livro: ");
    int pos = buscarIndice(a, codigo);
    if (pos == -1) {
        printf("Livro com codigo %d nao encontrado.\n", codigo);
        return;
    }

    exibirLivro(&a->livros[pos]);
    char resp[4];
    lerTexto("Confirma a exclusao? (s/n): ", resp, sizeof(resp));
    if (resp[0] != 's' && resp[0] != 'S') {
        printf("Exclusao cancelada.\n");
        return;
    }

    /* desloca os livros seguintes uma posicao para tras */
    for (int i = pos; i < a->total - 1; i++)
        a->livros[i] = a->livros[i + 1];
    a->total--;
    printf("Livro excluido com sucesso!\n");
}

/* ===================== ARQUIVOS ===================== */

/* Formato do arquivo: [total][proximoCodigo][Livro 1][Livro 2]... */
int salvarArquivo(const Acervo *a) {
    FILE *arq = fopen(ARQUIVO, "wb");
    if (arq == NULL) {
        printf("Erro ao abrir o arquivo para gravacao!\n");
        return 0;
    }

    fwrite(&a->total, sizeof(int), 1, arq);
    fwrite(&a->proximoCodigo, sizeof(int), 1, arq);
    size_t gravados = fwrite(a->livros, sizeof(Livro), a->total, arq);
    fclose(arq);

    if ((int) gravados != a->total) {
        printf("Erro ao gravar os dados!\n");
        return 0;
    }
    printf("Dados salvos em \"%s\" (%d livro(s)).\n", ARQUIVO, a->total);
    return 1;
}

int carregarArquivo(Acervo *a) {
    FILE *arq = fopen(ARQUIVO, "rb");
    if (arq == NULL) {
        printf("Arquivo \"%s\" nao encontrado. Iniciando acervo vazio.\n", ARQUIVO);
        return 0;
    }

    int total, proximo;
    if (fread(&total, sizeof(int), 1, arq) != 1 ||
        fread(&proximo, sizeof(int), 1, arq) != 1 || total < 0) {
        printf("Arquivo vazio ou corrompido. Iniciando acervo vazio.\n");
        fclose(arq);
        return 0;
    }

    /* garante espaco suficiente para todos os livros do arquivo */
    if (total > a->capacidade) {
        Livro *novo = (Livro *) realloc(a->livros, total * sizeof(Livro));
        if (novo == NULL) {
            printf("Erro: memoria insuficiente para carregar os dados!\n");
            fclose(arq);
            return 0;
        }
        a->livros = novo;
        a->capacidade = total;
    }

    int lidos = (int) fread(a->livros, sizeof(Livro), total, arq);
    fclose(arq);

    a->total = lidos;
    a->proximoCodigo = proximo;
    printf("%d livro(s) carregado(s) de \"%s\".\n", lidos, ARQUIVO);
    return 1;
}

/* ===================== PROGRAMA PRINCIPAL ===================== */

int main(void) {
    Acervo acervo;
    int opcao;

    inicializarAcervo(&acervo);
    carregarArquivo(&acervo);   /* recupera os dados ao iniciar */

    do {
        printf("\n========== SISTEMA DE BIBLIOTECA ==========\n");
        printf("1 - Cadastrar livro\n");
        printf("2 - Listar todos os livros\n");
        printf("3 - Consultar livro\n");
        printf("4 - Alterar livro\n");
        printf("5 - Excluir livro\n");
        printf("6 - Salvar dados\n");
        printf("0 - Sair (salva automaticamente)\n");
        opcao = lerInteiro("Escolha uma opcao: ");

        switch (opcao) {
            case 1: cadastrarLivro(&acervo); break;
            case 2: listarLivros(&acervo);   break;
            case 3: consultarLivro(&acervo); break;
            case 4: alterarLivro(&acervo);   break;
            case 5: excluirLivro(&acervo);   break;
            case 6: salvarArquivo(&acervo);  break;
            case 0:
                salvarArquivo(&acervo);
                printf("Encerrando o sistema...\n");
                break;
            default: printf("Opcao invalida!\n");
        }
    } while (opcao != 0);

    liberarAcervo(&acervo);
    return 0;
}
