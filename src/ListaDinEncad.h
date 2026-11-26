#ifndef LISTADINENCAD_H_INCLUDED
#define LISTADINENCAD_H_INCLUDED
#define NOTAS 3
#define LISTA_INVALIDA -1
#define LISTA_VAZIA -2
typedef struct lista Lista;

struct aluno{

    int matricula;
    char nome[50];
    float notas[NOTAS];
};

Lista *cria_lista(void);
void libera_lista(Lista *li);
int  lista_existe(Lista *li);
int  lista_vazia(Lista *li);
int  lista_cheia(Lista *li);
int  lista_tamanho(Lista *li);
int  lista_insere_inicio(Lista *li, struct aluno al);
int  lista_insere_final(Lista *li, struct aluno al);
int  lista_insere_ordenado(Lista *li, struct aluno al);
int  lista_remove_inicio(Lista *li);
int  lista_remove_final(Lista *li);
int  lista_remove_meio(Lista *li, int mat);
int  lista_consulta_matricula(Lista *li, struct aluno *al, int mat);
int lista_consulta_posicao(Lista *li, struct aluno *al, int pos);

#endif // LISTADINENCAD_H_INCLUDED
