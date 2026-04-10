#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LIVROS 100
#define MAX_USUARIOS 100
#define MAX_EMPRESTIMOS 200

//--------------------------------------
// STRUCTS
//--------------------------------------

typedef struct {
    int dia, mes, ano;
} Data;

typedef struct {
    int codigo;
    char titulo[100];
    char autor[80];
    char editora[60];
    int anoPublicacao;
    int exemplares;
} Livro;

typedef struct {
    int matricula;
    char nome[100];
    char curso[50];
    char telefone[15];
    Data cadastro;
} Usuario;

typedef struct {
    int codigoEmprestimo;
    int matricula;
    int codigoLivro;
    Data dataEmprestimo;
    Data dataPrevista;
    int status; // 1 = ativo, 0 = devolvido
    int renovacoes;
} Emprestimo;

//--------------------------------------
// VARIÁVEIS GLOBAIS
//--------------------------------------
Livro livros[MAX_LIVROS];
Usuario usuarios[MAX_USUARIOS];
Emprestimo emprestimos[MAX_EMPRESTIMOS];

int qLiv = 0, qUsu = 0, qEmp = 0;

//--------------------------------------
// FUNÇÕES DE DATA
//--------------------------------------

Data hoje() {
    time_t t = time(NULL);
    struct tm d = *localtime(&t);

    Data data;
    data.dia = d.tm_mday;
    data.mes = d.tm_mon + 1;
    data.ano = d.tm_year + 1900;

    return data;
}

Data adicionarDias(Data d, int dias) {
    struct tm t = {0};

    t.tm_mday = d.dia;
    t.tm_mon  = d.mes - 1;
    t.tm_year = d.ano - 1900;

    time_t tempo = mktime(&t);
    tempo += dias * 24 * 3600;

    struct tm novo = *localtime(&tempo);

    Data r;
    r.dia = novo.tm_mday;
    r.mes = novo.tm_mon + 1;
    r.ano = novo.tm_year + 1900;

    return r;
}

int estaAtrasado(Data dev) {
    Data h = hoje();

    struct tm a = {0}, b = {0};

    a.tm_mday = dev.dia; a.tm_mon = dev.mes - 1; a.tm_year = dev.ano - 1900;
    b.tm_mday = h.dia;   b.tm_mon = h.mes - 1;   b.tm_year = h.ano - 1900;

    return mktime(&b) > mktime(&a);
}

//--------------------------------------
// SALVAR E CARREGAR ARQUIVOS
//--------------------------------------

void salvarDados() {
    FILE *f;

    f = fopen("livros.txt", "w");
    for (int i = 0; i < qLiv; i++)
        fprintf(f, "%d|%s|%s|%s|%d|%d\n",
                livros[i].codigo, livros[i].titulo, livros[i].autor,
                livros[i].editora, livros[i].anoPublicacao, livros[i].exemplares);
    fclose(f);

    f = fopen("usuarios.txt", "w");
    for (int i = 0; i < qUsu; i++)
        fprintf(f, "%d|%s|%s|%s|%d/%d/%d\n",
                usuarios[i].matricula, usuarios[i].nome, usuarios[i].curso,
                usuarios[i].telefone,
                usuarios[i].cadastro.dia, usuarios[i].cadastro.mes, usuarios[i].cadastro.ano);
    fclose(f);

    f = fopen("emprestimos.txt", "w");
    for (int i = 0; i < qEmp; i++)
        fprintf(f, "%d|%d|%d|%d/%d/%d|%d/%d/%d|%d|%d\n",
                emprestimos[i].codigoEmprestimo,
                emprestimos[i].matricula,
                emprestimos[i].codigoLivro,
                emprestimos[i].dataEmprestimo.dia,
                emprestimos[i].dataEmprestimo.mes,
                emprestimos[i].dataEmprestimo.ano,
                emprestimos[i].dataPrevista.dia,
                emprestimos[i].dataPrevista.mes,
                emprestimos[i].dataPrevista.ano,
                emprestimos[i].status,
                emprestimos[i].renovacoes);
    fclose(f);
}

void carregarDados() {
    FILE *f = fopen("livros.txt", "r");
    if (f) {
        while (!feof(f)) {
            Livro L;
            if (fscanf(f, "%d|%[^|]|%[^|]|%[^|]|%d|%d\n",
                       &L.codigo, L.titulo, L.autor, L.editora,
                       &L.anoPublicacao, &L.exemplares) == 6) {
                livros[qLiv++] = L;
            }
        }
        fclose(f);
    }

    f = fopen("usuarios.txt", "r");
    if (f) {
        while (!feof(f)) {
            Usuario U;
            int d, m, a;
            if (fscanf(f, "%d|%[^|]|%[^|]|%[^|]|%d/%d/%d\n",
                       &U.matricula, U.nome, U.curso, U.telefone,
                       &d, &m, &a) == 7) {
                U.cadastro.dia = d; U.cadastro.mes = m; U.cadastro.ano = a;
                usuarios[qUsu++] = U;
            }
        }
        fclose(f);
    }

    f = fopen("emprestimos.txt", "r");
    if (f) {
        while (!feof(f)) {
            Emprestimo E;
            int d1, m1, a1, d2, m2, a2;

            if (fscanf(f, "%d|%d|%d|%d/%d/%d|%d/%d/%d|%d|%d\n",
                       &E.codigoEmprestimo, &E.matricula, &E.codigoLivro,
                       &d1, &m1, &a1, &d2, &m2, &a2, &E.status, &E.renovacoes) == 11) {

                E.dataEmprestimo.dia = d1;
                E.dataEmprestimo.mes = m1;
                E.dataEmprestimo.ano = a1;

                E.dataPrevista.dia = d2;
                E.dataPrevista.mes = m2;
                E.dataPrevista.ano = a2;

                emprestimos[qEmp++] = E;
            }
        }
    }
}

//--------------------------------------
// CADASTRAR LIVRO
//--------------------------------------

void cadastrarLivro() {
    Livro L;

    printf("Codigo: ");
    scanf("%d", &L.codigo);

    getchar();
    printf("Titulo: ");
    fgets(L.titulo, 100, stdin);
    L.titulo[strcspn(L.titulo, "\n")] = 0;

    printf("Autor: ");
    fgets(L.autor, 80, stdin);
    L.autor[strcspn(L.autor, "\n")] = 0;

    printf("Editora: ");
    fgets(L.editora, 60, stdin);
    L.editora[strcspn(L.editora, "\n")] = 0;

    printf("Ano: ");
    scanf("%d", &L.anoPublicacao);

    printf("Exemplares: ");
    scanf("%d", &L.exemplares);

    livros[qLiv++] = L;

    salvarDados();
}

//--------------------------------------
// CADASTRAR USUÁRIO
//--------------------------------------

void cadastrarUsuario() {
    Usuario U;

    printf("Matricula: ");
    scanf("%d", &U.matricula);

    getchar();
    printf("Nome: ");
    fgets(U.nome, 100, stdin);
    U.nome[strcspn(U.nome, "\n")] = 0;

    printf("Curso: ");
    fgets(U.curso, 50, stdin);
    U.curso[strcspn(U.curso, "\n")] = 0;

    printf("Telefone: ");
    fgets(U.telefone, 15, stdin);
    U.telefone[strcspn(U.telefone, "\n")] = 0;

    U.cadastro = hoje();

    usuarios[qUsu++] = U;

    salvarDados();
}

//--------------------------------------
// EMPRÉSTIMO
//--------------------------------------

void emprestar() {
    int mat, cod;

    printf("Matricula: ");
    scanf("%d", &mat);

    printf("Codigo do livro: ");
    scanf("%d", &cod);

    int u = -1, l = -1;

    for (int i = 0; i < qUsu; i++)
        if (usuarios[i].matricula == mat) u = i;

    for (int i = 0; i < qLiv; i++)
        if (livros[i].codigo == cod) l = i;

    if (u == -1 || l == -1) {
        printf("Usuario ou livro inexistente.\n");
        return;
    }

    Emprestimo E;
    E.codigoEmprestimo = qEmp + 1;
    E.matricula = mat;
    E.codigoLivro = cod;
    E.dataEmprestimo = hoje();
    E.dataPrevista = adicionarDias(E.dataEmprestimo, 7);
    E.status = 1;
    E.renovacoes = 0;

    emprestimos[qEmp++] = E;

    printf("Emprestado! Devolucao: %d/%d/%d\n",
           E.dataPrevista.dia, E.dataPrevista.mes, E.dataPrevista.ano);

    salvarDados();
}

//--------------------------------------
// DEVOLUÇÃO
//--------------------------------------

void devolver() {
    int cod;

    printf("Codigo do emprestimo: ");
    scanf("%d", &cod);

    for (int i = 0; i < qEmp; i++) {
        if (emprestimos[i].codigoEmprestimo == cod && emprestimos[i].status == 1) {
            emprestimos[i].status = 0;
            printf("Devolvido!\n");
            salvarDados();
            return;
        }
    }
    printf("Nao encontrado.\n");
}

//--------------------------------------
// RENOVAÇÃO (+7 dias)
//--------------------------------------

void renovar() {
    int cod;

    printf("Codigo do emprestimo: ");
    scanf("%d", &cod);

    for (int i = 0; i < qEmp; i++) {
        if (emprestimos[i].codigoEmprestimo == cod && emprestimos[i].status == 1) {

            emprestimos[i].dataPrevista =
                adicionarDias(emprestimos[i].dataPrevista, 7);

            emprestimos[i].renovacoes++;

            printf("Renovado! Nova data: %d/%d/%d\n",
                   emprestimos[i].dataPrevista.dia,
                   emprestimos[i].dataPrevista.mes,
                   emprestimos[i].dataPrevista.ano);

            salvarDados();
            return;
        }
    }

    printf("Nao encontrado.\n");
}

//--------------------------------------
// ATRASADOS
//--------------------------------------

void listarAtrasados() {
    printf("=== ATRASADOS ===\n");

    for (int i = 0; i < qEmp; i++) {
        if (emprestimos[i].status == 1 &&
            estaAtrasado(emprestimos[i].dataPrevista)) {

            printf("Emprestimo %d | Usuario: %d | Livro: %d | Previsto %d/%d/%d\n",
                emprestimos[i].codigoEmprestimo,
                emprestimos[i].matricula,
                emprestimos[i].codigoLivro,
                emprestimos[i].dataPrevista.dia,
                emprestimos[i].dataPrevista.mes,
                emprestimos[i].dataPrevista.ano);
        }
    }
}

//--------------------------------------
// BUSCA AVANÇADA
//--------------------------------------

void buscar() {
    int codigo;
    char titulo[100], autor[80];

    printf("Codigo (0 para ignorar): ");
    scanf("%d", &codigo);

    getchar();

    printf("Titulo (ENTER para ignorar): ");
    fgets(titulo, 100, stdin);
    titulo[strcspn(titulo, "\n")] = 0;

    printf("Autor (ENTER para ignorar): ");
    fgets(autor, 80, stdin);
    autor[strcspn(autor, "\n")] = 0;

    printf("=== RESULTADOS ===\n");

    for (int i = 0; i < qLiv; i++) {
        int ok = 1;

        if (codigo != 0 && livros[i].codigo != codigo)
            ok = 0;

        if (strlen(titulo) > 0 && strstr(livros[i].titulo, titulo) == NULL)
            ok = 0;

        if (strlen(autor) > 0 && strstr(livros[i].autor, autor) == NULL)
            ok = 0;

        if (ok)
            printf("Livro: %d | %s | %s\n",
                   livros[i].codigo, livros[i].titulo, livros[i].autor);
    }
}

//--------------------------------------
// MENU
//--------------------------------------

int main() {
    carregarDados();

    int op;

    do {
        printf("\n==== BIBLIOTECA ====\n");
        printf("1 - Cadastrar Livro\n");
        printf("2 - Cadastrar Usuario\n");
        printf("3 - Emprestar Livro\n");
        printf("4 - Devolver Livro\n");
        printf("5 - Renovar\n");
        printf("6 - Listar Atrasados\n");
        printf("7 - Busca Avancada\n");
        printf("0 - Sair\n");

        printf("Opcao: ");
        scanf("%d", &op);

        switch (op) {
            case 1: cadastrarLivro(); break;
            case 2: cadastrarUsuario(); break;
            case 3: emprestar(); break;
            case 4: devolver(); break;
            case 5: renovar(); break;
            case 6: listarAtrasados(); break;
            case 7: buscar(); break;
        }

    } while (op != 0);

    salvarDados();

    return 0;
}
