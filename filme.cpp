#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>

typedef struct {
    char titulo[50];
    char genero[30];
    int ano;
    char status;
} Filme;

void limpaBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void lerString(char *s, int tam) {
    fgets(s, tam, stdin);
    s[strcspn(s, "\n")] = '\0';
}

int tamanho(FILE *arq) {
    long atual = ftell(arq);
    fseek(arq, 0, SEEK_END);
    long fim = ftell(arq);
    fseek(arq, atual, SEEK_SET);
    return (int)(fim / sizeof(Filme));
}

void cadastrar(FILE *arq) {
    Filme f;
    char confirma;

    f.status = ' ';

    printf("\n=== CADASTRAR FILME ===\n");
    printf("Título: ");
    lerString(f.titulo, sizeof(f.titulo));

    printf("Gênero: ");
    lerString(f.genero, sizeof(f.genero));

    printf("Ano: ");
    scanf("%d", &f.ano);
    limpaBuffer();

    printf("Confirmar cadastro (s/n)? ");
    scanf("%c", &confirma);
    limpaBuffer();

    if (toupper(confirma) == 'S') {
        fseek(arq, 0, SEEK_END);
        fwrite(&f, sizeof(Filme), 1, arq);
        fflush(arq);
        printf("Filme cadastrado com sucesso!\n");
    } else {
        printf("Cadastro cancelado.\n");
    }
}

void consultar(FILE *arq) {
    int codigo;
    Filme f;
    int total = tamanho(arq);

    printf("\n=== CONSULTAR FILME ===\n");
    printf("Código do filme: ");
    scanf("%d", &codigo);
    limpaBuffer();

    if (codigo <= 0 || codigo > total) {
        printf("Código inválido!\n");
        return;
    }

    long pos = (codigo - 1) * sizeof(Filme);
    fseek(arq, pos, SEEK_SET);
    fread(&f, sizeof(Filme), 1, arq);

    printf("\n--- FILME %d ---\n", codigo);
    if (f.status == '*') 
        printf("[EXCLUÍDO]\n");

    printf("Título: %s\n", f.titulo);
    printf("Gênero: %s\n", f.genero);
    printf("Ano: %d\n", f.ano);
}

void excluir(FILE **arq) {
    int codigo, total, atual = 1;
    char confirma;
    Filme f;

    printf("\n=== EXCLUIR FILME ===\n");
    printf("Código: ");
    scanf("%d", &codigo);
    limpaBuffer();

    total = tamanho(*arq);

    if (codigo <= 0 || codigo > total) {
        printf("Código inválido!\n");
        return;
    }

    printf("Excluir DEFINITIVAMENTE? (s/n): ");
    scanf("%c", &confirma);
    limpaBuffer();

    if (toupper(confirma) != 'S') {
        printf("Exclusão cancelada.\n");
        return;
    }

    FILE *tmp = fopen("temp.dat", "wb");
    rewind(*arq);

    while (fread(&f, sizeof(Filme), 1, *arq) == 1) {
        if (atual != codigo)
            fwrite(&f, sizeof(Filme), 1, tmp);
        atual++;
    }

    fclose(*arq);
    fclose(tmp);

    remove("filmes.dat");
    rename("temp.dat", "filmes.dat");

    *arq = fopen("filmes.dat", "r+b");

    printf("Filme excluído definitivamente!\n");
}

void gerarRelatorio(FILE *arq) {
    char nomeArq[80];
    Filme f;
    int i, total;

    printf("\nNome do arquivo (sem extensão): ");
    lerString(nomeArq, sizeof(nomeArq));
    strcat(nomeArq, ".txt");

    FILE *txt = fopen(nomeArq, "w");
    total = tamanho(arq);

    fprintf(txt, "RELATÓRIO DE FILMES\n");
    fprintf(txt, "-------------------------------------------------------------\n");
    fprintf(txt, "COD   %-25s %-12s %-5s STATUS\n", "TÍTULO", "GÊNERO", "ANO");
    fprintf(txt, "-------------------------------------------------------------\n");

    for (i = 0; i < total; i++) {
        fseek(arq, i * sizeof(Filme), SEEK_SET);
        fread(&f, sizeof(Filme), 1, arq);

        fprintf(txt, "%03d   %-25s %-12s %-5d %s\n",
            i + 1,
            f.titulo,
            f.genero,
            f.ano,
            (f.status == '*' ? "EXCLUÍDO" : "ATIVO"));
    }

    fclose(txt);
    printf("Arquivo '%s' gerado com sucesso!\n", nomeArq);
}

int main(void) {
    setlocale(LC_ALL, "");
    FILE *arq = fopen("filmes.dat", "r+b");
    if (!arq) arq = fopen("filmes.dat", "w+b");

    int op;

    do {
        printf("\n========== MENU ==========\n");
        printf("1. Cadastrar Filme\n");
        printf("2. Consultar Filme\n");
        printf("3. Excluir Filme\n");
        printf("4. Gerar Relatório TXT\n");
        printf("0. Sair\n");
        printf("--------------------------\n");
        printf("Total de registros: %d\n", tamanho(arq));
        printf("Opção: ");

        scanf("%d", &op);
        limpaBuffer();

        switch (op) {
            case 1: cadastrar(arq); break;
            case 2: consultar(arq); break;
            case 3: excluir(&arq); break;
            case 4: gerarRelatorio(arq); break;
            case 0: printf("Saindo...\n"); break;
            default: printf("Opção inválida!\n");
        }

    } while (op != 0);

    fclose(arq);
    return 0;
}

