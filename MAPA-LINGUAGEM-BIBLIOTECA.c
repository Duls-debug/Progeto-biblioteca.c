#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- CONSTANTES ---
#define MAX 100 // Define o limite máximo de registros para os vetores estáticos

// ============================================================================
// --- ESTRUTURAS DE DADOS (MODELOS) ---
// ============================================================================

/*
 * Estrutura: Livro
 * Objetivo: Armazenar os dados de cada obra do acervo.
 * Detalhes:
 * - status: controla se o livro está disponível (1) ou indisponível (0).
 * - totalEmprestimos: contador usado para gerar o relatório de popularidade.
 */
struct Livro {
    int codigo;
    char titulo[100];
    char autor[80];
    char editora[60];
    int anoPublicacao;
    int quantidade;
    int status;
    int totalEmprestimos;
};

/*
 * Estrutura: Usuario
 * Objetivo: Armazenar dados pessoais dos leitores.
 * Detalhes: A matrícula é usada como identificador único (chave primária).
 */
struct Usuario {
    int matricula;
    char nome[100];
    char curso[50];
    char telefone[15];
    char dataCadastro[12]; // Formato string: "DD/MM/AAAA"
};

/*
 * Estrutura: Emprestimo
 * Objetivo: Relacionar um Usuário a um Livro e controlar datas.
 * Detalhes:
 * - ativo: (1) Indica que o livro está com o usuário. (0) Indica devolvido.
 */
struct Emprestimo {
    int codigoEmprestimo;
    int matriculaUsuario;
    int codigoLivro;
    char dataEmprestimo[12];
    char dataDevolucao[12];
    int ativo;
};

// ============================================================================
// --- VARIÁVEIS GLOBAIS (BANCO DE DADOS EM MEMÓRIA) ---
// ============================================================================
// Vetores globais permitem que todas as funções acessem e modifiquem os dados.
struct Livro acervo[MAX];
struct Usuario usuarios[MAX];
struct Emprestimo emprestimos[MAX];

// Contadores para controlar a quantidade real de itens cadastrados em cada vetor.
int qtdLivros = 0;
int qtdUsuarios = 0;
int qtdEmprestimos = 0;

// ============================================================================
// --- PROTÓTIPOS DAS FUNÇÕES ---
// ============================================================================
// Declaração antecipada das funções para organização do código.
void carregarDados();
void salvarDados();
void cadastrarLivro();
void cadastrarUsuario();
void realizarEmprestimo();
void realizarDevolucao();
void listarLivros();
void listarUsuarios();
void listarEmprestimosAtivos();
void relatorioMaisEmprestados();
void buscaAvancada();
void renovarEmprestimo();
void relatorioAtrasos();
void exibirManual();
int buscarLivroPorCodigo(int codigo);
int buscarUsuarioPorMatricula(int matricula);
int lerInteiro();

// ============================================================================
// --- FUNÇÃO PRINCIPAL (MAIN) ---
// ============================================================================
int main() {
    // Configuração para garantir que os prints apareçam imediatamente no console
    setbuf(stdout, 0);
    int opcao;

    // Carrega dados salvos anteriormente no início da execução (Persistência)
    carregarDados();

    // Loop do Menu Principal
    do {
        printf("\n=== SISTEMA DE BIBLIOTECA ===\n");
        printf("1.  Cadastrar Livro\n");
        printf("2.  Cadastrar Usuario\n");
        printf("3.  Realizar Emprestimo\n");
        printf("4.  Realizar Devolucao\n");
        printf("5.  Listar Livros\n");
        printf("6.  Listar Usuarios\n");
        printf("7.  Listar Emprestimos Ativos\n");
        printf("8.  Busca Avancada (Livros)\n");
        printf("9.  Relatorio Mais Emprestados\n");
        printf("10. Renovar Emprestimo\n");
        printf("11. Relatorio de Atrasos\n");
        printf("12. AJUDA / MANUAL DO USUARIO\n");
        printf("0.  Sair e Salvar\n");
        printf("------------------------------\n");
        printf("Escolha uma opcao: ");

        // Uso da função segura para ler inteiros
        opcao = lerInteiro();

        switch(opcao) {
            case 1: cadastrarLivro(); break;
            case 2: cadastrarUsuario(); break;
            case 3: realizarEmprestimo(); break;
            case 4: realizarDevolucao(); break;
            case 5: listarLivros(); break;
            case 6: listarUsuarios(); break;
            case 7: listarEmprestimosAtivos(); break;
            case 8: buscaAvancada(); break;
            case 9: relatorioMaisEmprestados(); break;
            case 10: renovarEmprestimo(); break;
            case 11: relatorioAtrasos(); break;
            case 12: exibirManual(); break;
            case 0:
                salvarDados(); // Salva tudo em arquivo binário antes de encerrar
                printf("Dados salvos com sucesso. Encerrando...\n");
                break;
            default: printf("Opcao invalida!\n"); system("pause");
        }
    } while (opcao != 0);

    return 0;
}

// ============================================================================
// --- FUNÇÕES UTILITÁRIAS ---
// ============================================================================

/*
 * Função: lerInteiro
 * Objetivo: Lê um número do teclado de forma segura (Blindagem).
 * Lógica: Lê a entrada como texto (fgets) e tenta converter para inteiro (sscanf).
 * Diferencial: Ignora linhas vazias (Enter acidental) para não poluir a tela com erros.
 */
int lerInteiro() {
    int numero;
    char buffer[100];
    while (1) {
        if (!fgets(buffer, 100, stdin)) return 0; // Tratamento de erro de leitura

        // Se a pessoa só deu Enter (linha vazia ou só \n), ignora e pede de novo
        if (buffer[0] == '\n') continue;

        if (sscanf(buffer, "%d", &numero) == 1) {
            return numero;
        }
        printf("Erro! Digite apenas numeros validos: ");
    }
}

// ============================================================================
// --- FUNÇÃO DO MANUAL ---
// ============================================================================

/*
 * Função: exibirManual
 * Objetivo: Exibir instruções de uso diretamente no console para orientar o usuário.
 */
void exibirManual() {
    printf("\n================================================================================\n");
    printf("                  MANUAL DO USUARIO - SISTEMA DE BIBLIOTECA\n");
    printf("================================================================================\n\n");

    printf("1. CADASTROS\n");
    printf("   - [1] Livros: O codigo do livro deve ser UNICO. Nao use numeros no titulo/autor.\n");
    printf("   - [2] Usuarios: A matricula deve ser UNICA. O telefone exige 9 digitos.\n\n");

    printf("2. OPERACOES (MOVIMENTACAO)\n");
    printf("   - [3] Emprestimo: Voce precisa do Codigo do Livro e Matricula do Usuario.\n");
    printf("         O sistema gerara um CODIGO DE EMPRESTIMO. Anote-o!\n");
    printf("   - [4] Devolucao: Digite o Codigo do Emprestimo para devolver.\n");
    printf("   - [10] Renovacao: Estende o prazo de devolucao de um emprestimo ativo.\n\n");

    printf("3. LISTAGENS (CONSULTAS)\n");
    printf("   - [5] Listar Livros: Mostra todo o acervo e a quantidade disponivel.\n");
    printf("   - [6] Listar Usuarios: Mostra todos os leitores cadastrados.\n");
    printf("   - [7] Listar Emprestimos Ativos: Mostra quem esta com livro emprestado agora.\n\n");

    printf("4. RELATORIOS E BUSCAS AVANCADAS\n");
    printf("   - [8] Busca Avancada: Digite parte do nome para achar um livro (ex: 'Harry').\n");
    printf("   - [9] Mais Emprestados: Ranking dos livros mais populares.\n");
    printf("   - [11] Atrasos: Lista simples de pendencias para conferencia.\n\n");

    printf("DICA IMPORTANTE:\n");
    printf("   - Sempre saia pela opcao [0] para que seus dados sejam SALVOS no computador.\n");
    printf("================================================================================\n");
    system("pause");
}

// ============================================================================
// --- IMPLEMENTAÇÃO DAS FUNCIONALIDADES AVANÇADAS (PARTE 5) ---
// ============================================================================

/*
 * Função: relatorioMaisEmprestados
 * Objetivo: Exibe um 'ranking' dos livros mais populares.
 * Lógica: Utiliza o algoritmo Bubble Sort para ordenar temporariamente
 * o vetor com base no campo 'totalEmprestimos' (decrescente).
 */
void relatorioMaisEmprestados() {
    struct Livro auxiliar;
    int i, j;
    int encontrou = 0;

    printf("\n--- TOP LIVROS MAIS EMPRESTADOS ---\n");

    for (i = 0; i < qtdLivros; i++) {
        for (j = i + 1; j < qtdLivros; j++) {
            // Se o atual for menor que o próximo, troca de lugar
            if (acervo[i].totalEmprestimos < acervo[j].totalEmprestimos) {
                auxiliar = acervo[i];
                acervo[i] = acervo[j];
                acervo[j] = auxiliar;
            }
        }
    }

    for (i = 0; i < qtdLivros; i++) {
        if (acervo[i].totalEmprestimos > 0) {
            printf("%d. Lugar: %s (Emprestado %d vezes)\n",
                   i+1, acervo[i].titulo, acervo[i].totalEmprestimos);
            encontrou = 1;
        }
    }
    if (encontrou == 0) {
        printf("Nenhum livro foi emprestado ate o momento para gerar o ranking.\n");
    }
    printf("--------------------------------------\n");
    system("pause");
}

/*
 * Função: buscaAvancada
 * Objetivo: Permitir encontrar livros digitando apenas parte do nome.
 * Lógica: Usa a função 'strstr' para verificar se o termo digitado
 * existe dentro do Título ou do Autor.
 */
void buscaAvancada() {
    char termo[100];
    int encontrou = 0;
    int i;

    printf("\n--- BUSCA AVANCADA DE LIVROS ---\n");
    printf("Digite uma palavra do Titulo ou Autor: ");
    // O espaço antes do % limpa o buffer automaticamente
    scanf(" %[^\n]s", termo);

    printf("\nResultados encontrados para '%s':\n", termo);

    for (i = 0; i < qtdLivros; i++) {
        if (strstr(acervo[i].titulo, termo) != NULL || strstr(acervo[i].autor, termo) != NULL) {
            printf("- Cod: %d | Titulo: %s | Autor: %s\n",
                   acervo[i].codigo, acervo[i].titulo, acervo[i].autor);
            encontrou = 1;
        }
    }

    if (encontrou == 0) {
        printf("Nenhum livro encontrado.\n");
    }
    system("pause");
}

/*
 * Função: renovarEmprestimo
 * Objetivo: Alterar a data de devolução de um empréstimo ativo.
 * Lógica: Busca o empréstimo pelo ID, verifica se está ativo e solicita
 * uma nova data com as devidas validações.
 */
void renovarEmprestimo() {
    int idEmp, i, pos = -1;
    int dia, mes, ano;

    printf("\n--- RENOVACAO DE LIVRO ---\n");
    printf("Digite o Codigo do Emprestimo para renovar: ");
    idEmp = lerInteiro();

    // Busca linear
    for (i = 0; i < qtdEmprestimos; i++) {
        if (emprestimos[i].codigoEmprestimo == idEmp && emprestimos[i].ativo == 1) {
            pos = i;
            break;
        }
    }

    if (pos == -1) {
        printf("Emprestimo nao encontrado ou ja devolvido!\n");
        system("pause");
        return;
    }

    printf("Emprestimo localizado: Livro Cod %d com Usuario Mat %d\n",
           emprestimos[pos].codigoLivro, emprestimos[pos].matriculaUsuario);
    printf("Data Devolucao Atual: %s\n", emprestimos[pos].dataDevolucao);

    // Validação da nova data
    do {
        printf("\nInforme a NOVA Data de Devolucao:\n");
        printf("Dia (1-31): "); scanf("%d", &dia); fflush(stdin);
        printf("Mes (1-12): "); scanf("%d", &mes); fflush(stdin);
        printf("Ano: "); scanf("%d", &ano);

        if (dia < 1 || dia > 31 || mes < 1 || mes > 12 || ano < 2025) {
            printf("\nERRO: Data invalida!\n");
        } else {
            break;
        }
    } while (1);

    sprintf(emprestimos[pos].dataDevolucao, "%02d/%02d/%04d", dia, mes, ano);
    printf("Renovacao realizada com sucesso! Nova data: %s\n", emprestimos[pos].dataDevolucao);
    system("pause");
}

/*
 * Função: relatorioAtrasos
 * Objetivo: Listar empréstimos pendentes para conferência.
 * Lógica: Filtra e exibe apenas empréstimos com status 'ativo' igual a 1.
 */
void relatorioAtrasos() {
    printf("\n--- MONITORAMENTO DE DEVOLUCOES ---\n");
    printf("Lista de usuarios que AINDA nao devolveram:\n\n");

    int temPendente = 0;
    for (int i = 0; i < qtdEmprestimos; i++) {
        if (emprestimos[i].ativo == 1) {
            printf(">> Emprestimo %d | Usuario Mat: %d\n",
                   emprestimos[i].codigoEmprestimo, emprestimos[i].matriculaUsuario);
            printf("   Livro Cod: %d\n", emprestimos[i].codigoLivro);
            printf("   DATA PREVISTA: %s\n", emprestimos[i].dataDevolucao);
            printf("--------------------------------------------\n");
            temPendente = 1;
        }
    }

    if (!temPendente) printf("Nenhum emprestimo pendente no momento.\n");
    system("pause");
}

// ============================================================================
// --- PERSISTÊNCIA DE DADOS (ARQUIVOS) ---
// ============================================================================

/*
 * Funções: salvarDados e carregarDados
 * Objetivo: Gravar e ler os vetores do disco rígido.
 * Metodo: Arquivos Binários ('wb'/'rb'). Isso permite salvar a struct inteira
 * de uma vez, garantindo integridade e facilidade de leitura.
 */
void salvarDados() {
    FILE *f;

    f = fopen("livros.bin", "wb");
    if (f != NULL) {
        fwrite(&qtdLivros, sizeof(int), 1, f);
        fwrite(acervo, sizeof(struct Livro), qtdLivros, f);
        fclose(f);
    }
    f = fopen("usuarios.bin", "wb");
    if (f != NULL) {
        fwrite(&qtdUsuarios, sizeof(int), 1, f);
        fwrite(usuarios, sizeof(struct Usuario), qtdUsuarios, f);
        fclose(f);
    }
    f = fopen("emprestimos.bin", "wb");
    if (f != NULL) {
        fwrite(&qtdEmprestimos, sizeof(int), 1, f);
        fwrite(emprestimos, sizeof(struct Emprestimo), qtdEmprestimos, f);
        fclose(f);
    }
}

void carregarDados() {
    FILE *f;
    f = fopen("livros.bin", "rb");
    if (f != NULL) {
        fread(&qtdLivros, sizeof(int), 1, f);
        fread(acervo, sizeof(struct Livro), qtdLivros, f);
        fclose(f);
    }
    f = fopen("usuarios.bin", "rb");
    if (f != NULL) {
        fread(&qtdUsuarios, sizeof(int), 1, f);
        fread(usuarios, sizeof(struct Usuario), qtdUsuarios, f);
        fclose(f);
    }
    f = fopen("emprestimos.bin", "rb");
    if (f != NULL) {
        fread(&qtdEmprestimos, sizeof(int), 1, f);
        fread(emprestimos, sizeof(struct Emprestimo), qtdEmprestimos, f);
        fclose(f);
    }
}

// ============================================================================
// --- FUNÇÕES DE BUSCA (HELPERS) ---
// ============================================================================

int buscarLivroPorCodigo(int codigo) {
    for (int i = 0; i < qtdLivros; i++) {
        if (acervo[i].codigo == codigo) return i; // Retorna o índice encontrado
    }
    return -1; // Retorna -1 se não encontrar
}

int buscarUsuarioPorMatricula(int matricula) {
    for (int i = 0; i < qtdUsuarios; i++) {
        if (usuarios[i].matricula == matricula) return i;
    }
    return -1;
}

// ============================================================================
// --- FUNÇÕES DE CADASTRO (CORE) ---
// ============================================================================

/*
 * Função: cadastrarLivro
 * Objetivo: Inserir novo livro no acervo.
 * Validações: Duplicidade de código, campos numéricos em texto, ano válido.
 */
void cadastrarLivro() {
    int codigoTemp;
    int i;
    int nomeValido = 0;

    if (qtdLivros >= MAX) {
        printf("Acervo cheio!\n");
        system("pause");
        return;
    }
    printf("\n--- CADASTRO DE LIVRO ---\n");
    printf("Codigo (numerico): ");
    codigoTemp = lerInteiro();

    if (buscarLivroPorCodigo(codigoTemp) != -1) {
        printf("\nERRO: Ja existe um livro com o codigo %d!\n", codigoTemp);
        printf("Cadastro cancelado.\n");
        system("pause");
        return;
    }
    acervo[qtdLivros].codigo = codigoTemp;

    printf("Titulo: ");
    scanf(" %[^\n]s", acervo[qtdLivros].titulo);
    fflush(stdin);

    // Validação para impedir números no nome do Autor
    do {
        printf("Autor: ");
        scanf(" %[^\n]s", acervo[qtdLivros].autor);
        fflush(stdin);
        nomeValido = 1;
        for (i = 0; acervo[qtdLivros].autor[i] != '\0'; i++) {
            if (acervo[qtdLivros].autor[i] >= '0' && acervo[qtdLivros].autor[i] <= '9') {
                nomeValido = 0;
                printf("Erro: O autor nao pode conter numeros! Tente novamente.\n");
                break;
            }
        }
    } while (nomeValido == 0);

    // Validação para Editora
    do {
        printf("Editora: ");
        scanf(" %[^\n]s", acervo[qtdLivros].editora);
        fflush(stdin);
        nomeValido = 1;
        for (i = 0; acervo[qtdLivros].editora[i] != '\0'; i++) {
            if (acervo[qtdLivros].editora[i] >= '0' && acervo[qtdLivros].editora[i] <= '9') {
                nomeValido = 0;
                printf("Erro: O nome da editora nao pode conter numeros!\n");
                break;
            }
        }
    } while (nomeValido == 0);

    // Validação do Ano
    do {
        printf("Ano Publicacao: ");
        acervo[qtdLivros].anoPublicacao = lerInteiro();
        if (acervo[qtdLivros].anoPublicacao < 1400 || acervo[qtdLivros].anoPublicacao > 2030) {
            printf("Erro: Ano invalido! (Entre 1400 e 2030).\n");
        } else {
            break;
        }
    } while (1);

    printf("Quantidade de Exemplares: ");
    acervo[qtdLivros].quantidade = lerInteiro();

    acervo[qtdLivros].status = 1;
    acervo[qtdLivros].totalEmprestimos = 0;
    qtdLivros++;
    printf("Livro cadastrado com sucesso!\n");
    system("pause");
}

/*
 * Função: cadastrarUsuario
 * Objetivo: Inserir novo leitor.
 * Validações: Matrícula única, nome sem números, telefone com tamanho fixo.
 */
void cadastrarUsuario() {
    int dia, mes, ano;
    int mariculaTemp;

    if (qtdUsuarios >= MAX) {
        printf("Limite atingido!\n");
        system("pause");
        return;
    }
    printf("\n--- CADASTRO DE USUARIO ---\n");
    printf("Matricula (numerico): ");
    mariculaTemp = lerInteiro();

    if (buscarUsuarioPorMatricula(mariculaTemp) != -1) {
        printf("\nERRO: Ja existe um usuario com o codigo %d!\n", mariculaTemp);
        printf("Cadastro cancelado.\n");
        system("pause");
        return;
    }
    usuarios[qtdUsuarios].matricula = mariculaTemp;

    int nomeValido = 0;
    do {
        printf("Nome Completo: ");
        scanf(" %[^\n]s", usuarios[qtdUsuarios].nome);
        fflush(stdin);
        nomeValido = 1;
        for (int i = 0; usuarios[qtdUsuarios].nome[i] != '\0'; i++) {
            if (usuarios[qtdUsuarios].nome[i] >= '0' && usuarios[qtdUsuarios].nome[i] <= '9') {
                nomeValido = 0;
                printf("Erro: O nome nao pode conter numeros!\n");
                break;
            }
        }
    } while (nomeValido == 0);

    printf("Curso: ");
    scanf(" %[^\n]s", usuarios[qtdUsuarios].curso);
    fflush(stdin);

    // Validação rigorosa de telefone (9 dígitos numéricos)
    int telefoneValido = 0;
    do {
        printf("Telefone: ");
        scanf(" %[^\n]s", usuarios[qtdUsuarios].telefone);
        fflush(stdin);
        telefoneValido = 1;
        if (strlen(usuarios[qtdUsuarios].telefone) != 9) {
            printf("Erro: O telefone precisa ter exatamente 9 digitos!\n");
            telefoneValido = 0;
        } else {
            for (int i = 0; usuarios[qtdUsuarios].telefone[i] != '\0'; i++) {
                if (usuarios[qtdUsuarios].telefone[i] < '0' || usuarios[qtdUsuarios].telefone[i] > '9') {
                    printf("Erro: Digite apenas numeros!\n");
                    telefoneValido = 0;
                    break;
                }
            }
        }
    } while (telefoneValido == 0);

    // Validação de Data lógica
    do {
        printf("\nInforme a Data de Cadastro:\n");
        printf("Dia: "); dia = lerInteiro();
        printf("Mes: "); mes = lerInteiro();
        printf("Ano: "); ano = lerInteiro();
        if (dia < 1 || dia > 31 || mes < 1 || mes > 12 || ano < 1900) {
            printf("\nERRO: Data invalida!\n");
        } else {
            break;
        }
    } while (1);

    sprintf(usuarios[qtdUsuarios].dataCadastro, "%02d/%02d/%04d", dia, mes, ano);
    qtdUsuarios++;
    printf("Usuario cadastrado com sucesso!\n");
    system("pause");
}

/*
 * Função: realizarEmprestimo
 * Objetivo: Registrar saída de livro.
 * Lógica: Verifica estoque, gera ID automático e atualiza status.
 */
void realizarEmprestimo() {
    int codLivro, matUser;
    int dia, mes, ano;
    printf("\n--- NOVO EMPRESTIMO ---\n");

    printf("Digite o Codigo do Livro: ");
    codLivro = lerInteiro();
    int posLivro = buscarLivroPorCodigo(codLivro);

    if (posLivro == -1) {
        printf("Livro nao encontrado!\n");
        system("pause");
        return;
    }
    if (acervo[posLivro].quantidade <= 0) {
        printf("Livro sem estoque disponivel!\n");
        system("pause");
        return;
    }

    printf("Digite a Matricula do Usuario: ");
    matUser = lerInteiro();
    int posUser = buscarUsuarioPorMatricula(matUser);

    if (posUser == -1) {
        printf("Usuario nao encontrado!\n");
        system("pause");
        return;
    }

    int idGerado = qtdEmprestimos + 1;
    emprestimos[qtdEmprestimos].codigoEmprestimo = idGerado;
    emprestimos[qtdEmprestimos].codigoLivro = codLivro;
    emprestimos[qtdEmprestimos].matriculaUsuario = matUser;
    emprestimos[qtdEmprestimos].ativo = 1;

    do {
        printf("\nInforme a Data do Emprestimo:\n");
        printf("Dia: "); dia = lerInteiro();
        printf("Mes: "); mes = lerInteiro();
        printf("Ano: "); ano = lerInteiro();
        if (dia < 1 || dia > 31 || mes < 1 || mes > 12 || ano < 2025) {
            printf("\nERRO: Data invalida!\n");
        } else { break; }
    } while (1);
    sprintf(emprestimos[qtdEmprestimos].dataEmprestimo, "%02d/%02d/%04d", dia, mes, ano);

    do {
        printf("\nInforme a Data Prevista de Devolucao:\n");
        printf("Dia: "); dia = lerInteiro();
        printf("Mes: "); mes = lerInteiro();
        printf("Ano: "); ano = lerInteiro();
        if (dia < 1 || dia > 31 || mes < 1 || mes > 12 || ano < 2025) {
            printf("\nERRO: Data invalida!\n");
        } else { break; }
    } while (1);
    sprintf(emprestimos[qtdEmprestimos].dataDevolucao, "%02d/%02d/%04d", dia, mes, ano);

    acervo[posLivro].quantidade--;
    if (acervo[posLivro].quantidade == 0) acervo[posLivro].status = 0;
    acervo[posLivro].totalEmprestimos++;

    qtdEmprestimos++;
    printf("\n=========================================\n");
    printf("SUCESSO! EMPRESTIMO REALIZADO.\n");
    printf("CODIGO DO EMPRESTIMO: >>> %d <<<\n", idGerado);
    printf("=========================================\n");
    system("pause");
}

/*
 * Função: realizarDevolucao
 * Objetivo: Registrar entrada de livro.
 * Lógica: Localiza empréstimo ativo e devolve o item ao estoque.
 */
void realizarDevolucao() {
    int codEmp;
    printf("\n--- DEVOLUCAO ---\n");
    printf("Digite o Codigo do Emprestimo (ou 0 para listar ativos): ");
    codEmp = lerInteiro();

    if (codEmp == 0) {
        listarEmprestimosAtivos();
        return;
    }

    int posEmp = -1;
    for (int i = 0; i < qtdEmprestimos; i++) {
        if (emprestimos[i].codigoEmprestimo == codEmp) {
            posEmp = i;
            break;
        }
    }

    if (posEmp == -1 || emprestimos[posEmp].ativo == 0) {
        printf("Emprestimo nao encontrado ou ja devolvido.\n");
        system("pause");
        return;
    }

    emprestimos[posEmp].ativo = 0;
    int posLivro = buscarLivroPorCodigo(emprestimos[posEmp].codigoLivro);
    if (posLivro != -1) {
        acervo[posLivro].quantidade++;
        acervo[posLivro].status = 1;
    }
    printf("Livro devolvido com sucesso!\n");
    system("pause");
}

// ============================================================================
// --- FUNÇÕES DE LISTAGEM ---
// ============================================================================

void listarLivros() {
    printf("\n--- LISTA DE LIVROS ---\n");
    // Verifica se a lista está vazia
    if (qtdLivros == 0) {
        printf("Nenhum livro cadastrado no momento.\n");
        system("pause");
        return;
    }
    for (int i = 0; i < qtdLivros; i++) {
        printf("Cod: %d || Titulo: %s || Autor: %s || Qtd: %d\n",
               acervo[i].codigo, acervo[i].titulo, acervo[i].autor, acervo[i].quantidade);
    }
    system("pause");
}

void listarUsuarios() {
    printf("\n--- LISTA DE USUARIOS ---\n");
    // Verifica se a lista está vazia
    if (qtdUsuarios == 0) {
        printf("Nenhum usuario cadastrado no momento.\n");
        system("pause");
        return;
    }
    for (int i = 0; i < qtdUsuarios; i++) {
        printf("Matricula: %d || Nome: %s || Curso: %s\n",
               usuarios[i].matricula, usuarios[i].nome, usuarios[i].curso);
    }
    system("pause");
}

void listarEmprestimosAtivos() {
    int encontrou = 0;
    printf("\n--- EMPRESTIMOS EM ANDAMENTO ---\n");
    for (int i = 0; i < qtdEmprestimos; i++) {
        if (emprestimos[i].ativo == 1) {
            printf("Cod Emp: %d || Livro Cod: %d || Usuario Mat: %d || Data: %s\n",
                   emprestimos[i].codigoEmprestimo,
                   emprestimos[i].codigoLivro,
                   emprestimos[i].matriculaUsuario,
                   emprestimos[i].dataEmprestimo);
            encontrou = 1;
        }
    }
    if (encontrou == 0) {
        printf("Nenhum emprestimo ativo no momento.\n");
    }
    system("pause");
}