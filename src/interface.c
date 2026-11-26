#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "ListaDinEncad.h"
#include "interface.h"

#ifdef _WIN32
#define LIMPAR_TELA "cls"
#else
#define LIMPAR_TELA "clear"
#endif

static void pausar_tela(void);
static void ler_linha(char *destino, int tamanho);
static int  ler_inteiro(void);
static float ler_real(void);

static int  exige_lista_principal(char opcao);
static char exibir_opcao_lista(void);
static int  exibir_opcao_operacoes(void);
static void tratar_opcao_principal(char opcao, Lista **li);
static void tratar_opcao_submenu(int opcao, Lista *li);

static void ler_aluno(struct aluno *al);
static void exibir_aluno(struct aluno al);

void exibir_painel(void){

    Lista *li = NULL;

    char opcaoLista;

    do{

       opcaoLista = exibir_opcao_lista();
       tratar_opcao_principal(opcaoLista, &li);

    }while(opcaoLista != 'S');

    if(li != NULL) libera_lista(li);

}

static char exibir_opcao_lista(void){

    char opcao = '\0';
    char linha[16];
        printf("\n[S] - Sair");
        printf("\n[N] - Criar lista");
        printf("\n[E] - Verificar se a lista existe");
        printf("\n[C] - Verificar se a lista esta cheia");
        printf("\n[V] - Verificar se a lista esta vazia");
        printf("\n[T] - Verificar tamanho da lista");
        printf("\n[D] - Destruir lista");
        printf("\n[O] - Operacoes");
        printf("\nOpcao: ");
        ler_linha(linha, sizeof linha);
        sscanf(linha, " %c", &opcao);

    return toupper((unsigned char)opcao);
}

static int exibir_opcao_operacoes(void){

     int opcao;
        printf("\n[0] - Voltar");
        printf("\n[1] - Inserir no inicio da lista");
        printf("\n[2] - Inserir no final da lista");
        printf("\n[3] - Inserir ordenado na lista");
        printf("\n[4] - Remover do inicio da lista");
        printf("\n[5] - Remover do final da lista");
        printf("\n[6] - Remover do meio da lista");
        printf("\n[7] - Consultar conteudo pela matricula");
        printf("\n[8] - Consultar conteudo pela posicao");
        printf("\nOpcao: ");
        opcao = ler_inteiro();

    return opcao;
}

static void ler_aluno(struct aluno *al){

    if(al == NULL) return;

    puts("============== CADASTRO ==============");

    printf("\n ! Nome: ");
    ler_linha(al->nome, sizeof al->nome);

    printf("\n ! Insira a matricula do aluno: ");
    al->matricula = ler_inteiro();

    printf("\n ! Insira as 3 notas: ");

    for(int i = 0; i < NOTAS; i++){
        printf("\n[%d] - Nota: ", i+1);
        al->notas[i] = ler_real();
    }
    pausar_tela();
    system(LIMPAR_TELA);
}

static void exibir_aluno(struct aluno al){

    printf("\nNome: %s", al.nome);
    printf("\nMatricula: %d", al.matricula);
    for(int i = 0; i < NOTAS; i++){
        printf("\n[%d] - Nota: %.2f", i+1, al.notas[i]);
    }
}

static int exige_lista_principal(char opcao){
    return (opcao == 'O' || opcao == 'C' || opcao == 'V' || opcao == 'T' || opcao == 'D');
}

static void tratar_opcao_principal(char opcao, Lista **li){

    if(exige_lista_principal(opcao) && !lista_existe(*li)){
        system(LIMPAR_TELA);
        puts("Crie a lista primeiro (Opcao N)");
        return;
    }

    switch(opcao){
        case 'N':{
            system(LIMPAR_TELA);
            if(lista_existe(*li)){
                puts("A lista ja foi criada.");
            } else {
                 *li = cria_lista();
                 puts(lista_existe(*li) ? "Lista criada." : "Erro: sem memoria.");
            }
            break;
        }
        case 'E':{
            system(LIMPAR_TELA);
            printf("Lista %s.\n", lista_existe(*li) ? "existe" : "nao existe");
            break;
        }
        case 'V':{
            system(LIMPAR_TELA);
            printf("Lista %s.\n", lista_vazia(*li) ? "esta vazia" : "nao esta vazia");
            break;
        }
        case 'C':{
            system(LIMPAR_TELA);
            printf("Lista %s.\n", lista_cheia(*li) ? "esta cheia" : "nao esta cheia");
            break;
        }
        case 'T':{
            system(LIMPAR_TELA);
            printf("Tamanho da lista: %d.\n", lista_tamanho(*li));
            break;
        }
        case 'O':{
            system(LIMPAR_TELA);
            int opcaoOperadores = exibir_opcao_operacoes();
            tratar_opcao_submenu(opcaoOperadores, *li);
            break;
        }
        case 'D':{
            system(LIMPAR_TELA);
            libera_lista(*li);
            *li = NULL;
            puts("Lista destruida.");
            break;
        }
        case 'S':{
            system(LIMPAR_TELA);
            puts("Encerrando.");
            pausar_tela();
            break;
        }
        default:
            system(LIMPAR_TELA);
            puts("Opcao invalida.");
    }

}

static void tratar_opcao_submenu(int opcao, Lista *li){

    struct aluno al;
    switch(opcao){
        case 0: break;
        case 1: {
            system(LIMPAR_TELA);
            ler_aluno(&al);
            printf("\n%s.\n", lista_insere_inicio(li,al) == 1 ? "Inserido com sucesso" : "Falha ao inserir");
            break;
        }
        case 2:{
            system(LIMPAR_TELA);
            ler_aluno(&al);
            printf("\n%s.\n", lista_insere_final(li,al) == 1 ? "Inserido com sucesso" : "Falha ao inserir");
            break;
        }
        case 3:{
            system(LIMPAR_TELA);
            ler_aluno(&al);
            printf("\n%s.\n", lista_insere_ordenado(li,al) == 1 ? "Inserido com sucesso" : "Falha ao inserir");
            break;
        }
        case 4:{
            system(LIMPAR_TELA);
            printf("\n%s.\n", lista_remove_inicio(li) == 1 ? "Removido com sucesso" : "Nada removido");
            break;
        }
        case 5:{
            system(LIMPAR_TELA);
            printf("\n%s.\n", lista_remove_final(li) == 1 ? "Removido com sucesso" : "Nada removido");
            break;
        }
        case 6:{
            system(LIMPAR_TELA);
            int matricula;
            printf("\nDigite a matricula: ");
            matricula = ler_inteiro();
            printf("\n%s.\n", lista_remove_meio(li, matricula) == 1 ? "Removido com sucesso" : "Nada removido");
            break;
        }
        case 7:{
            system(LIMPAR_TELA);
            int matricula;
            printf("\nDigite a matricula: ");
            matricula = ler_inteiro();
            if(lista_consulta_matricula(li, &al, matricula) == 1){
                puts("\nConsulta realizada com sucesso.");
                exibir_aluno(al);
            }
            else{
                puts("\nAluno nao encontrado.");
            }
            pausar_tela();
            system(LIMPAR_TELA);
            break;
            }
        case 8:{
            system(LIMPAR_TELA);
            int posicao;
            printf("\nDigite a posicao: ");
            posicao = ler_inteiro();
            if(lista_consulta_posicao(li, &al, posicao) == 1){
                puts("\nConsulta realizada com sucesso.");
                exibir_aluno(al);
            }
            else{
                puts("\nPosicao nao encontrada.");
            }
            pausar_tela();
            system(LIMPAR_TELA);
            break;
        }
        default:
            system(LIMPAR_TELA);
            puts("Opcao invalida.");
    }
}

/* Le uma linha inteira e descarta o que passar do tamanho do vetor */
static void ler_linha(char *destino, int tamanho){

    int c;

    if(fgets(destino, tamanho, stdin) == NULL) exit(EXIT_FAILURE);

    if(strchr(destino, '\n') == NULL){
        while((c = getchar()) != '\n' && c != EOF);
    }

    destino[strcspn(destino, "\n")] = '\0';
}

static int ler_inteiro(void){

    char linha[64], sobra;
    int valor;

    for(;;){
        ler_linha(linha, sizeof linha);
        if(sscanf(linha, "%d %c", &valor, &sobra) == 1) return valor;
        printf("Valor invalido. Digite um numero inteiro: ");
    }
}

static float ler_real(void){

    char linha[64], sobra;
    float valor;

    for(;;){
        ler_linha(linha, sizeof linha);
        if(sscanf(linha, "%f %c", &valor, &sobra) == 1) return valor;
        printf("Valor invalido. Digite um numero (use ponto, ex: 7.5): ");
    }
}

static void pausar_tela(void){

    int c;

    printf("\n\nPressione ENTER para continuar...");

    while((c = getchar()) != '\n' && c != EOF);

    system(LIMPAR_TELA);
}
