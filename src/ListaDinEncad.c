#include <stdio.h>
#include <stdlib.h>
#include "ListaDinEncad.h"

typedef struct elemento no;

struct elemento{
    struct aluno al;
    no *prox;
    no *ant;
};

struct lista{
    no *head;
    no *tail;
};

Lista *cria_lista(void){

    Lista *li = (Lista *)malloc(sizeof(Lista));

    if(li != NULL){
        li->head = NULL;
        li->tail = NULL;
    }

    return li;

}

void libera_lista(Lista *li){

    if(li == NULL) return;

    no *aux;

    while(li->head != NULL){
        aux = li->head;
        li->head = aux->prox;
        free(aux);

    }

    free(li);
}

int lista_existe(Lista *li){

    return (li != NULL);
}

int lista_vazia(Lista *li){

    if(li == NULL) return LISTA_INVALIDA;

    return (li->head == NULL);

}

int lista_cheia(Lista *li){

    if(li == NULL) return LISTA_INVALIDA;

    no *teste = (no *)malloc(sizeof(no));

    if(teste == NULL) return 1;

    free(teste);
    return 0;
}

int lista_tamanho(Lista *li){

    if(li == NULL) return LISTA_INVALIDA;

    no *aux = li->head;
    int cont = 0;

    while(aux != NULL){
        cont++;
        aux = aux->prox;
    }

    return cont;

}

int lista_insere_inicio(Lista *li, struct aluno al){

    if(li == NULL) return LISTA_INVALIDA;

    no *novo = (no *)malloc(sizeof(no));

    if(novo == NULL) return 0;

    novo->ant = NULL;
    novo->al = al;

    if(li->head == NULL){
        novo->prox = NULL;
        li->head = novo;
        li->tail = novo;
        return 1;
    }

    novo->prox = li->head;
    li->head->ant = novo;
    li->head = novo;

    return 1;
}

int lista_insere_final(Lista *li, struct aluno al){

    if(li == NULL) return LISTA_INVALIDA;

    no *novo = (no *)malloc(sizeof(no));

    if(novo == NULL) return 0;

    novo->prox = NULL;
    novo->al = al;

    if(li->head == NULL){
        novo->ant = NULL;
        li->head = novo;
        li->tail = novo;
        return 1;
    }

    novo->ant = li->tail;
    li->tail->prox = novo;
    li->tail = novo;

    return 1;
}

int lista_insere_ordenado(Lista *li, struct aluno al){

    if(li == NULL) return LISTA_INVALIDA;

    no *aux = li->head;

    while(aux != NULL && aux->al.matricula < al.matricula){
        aux = aux->prox;
    }

    if(aux == li->head){                  // lista vazia ou menor que todos
        return lista_insere_inicio(li, al);
    }

    if(aux == NULL){                      // maior que todos
        return lista_insere_final(li, al);
    }

    no *novo = (no *)malloc(sizeof(no));  // meio
    if(novo == NULL) return 0;

    novo->al = al;

    novo->ant = aux->ant;
    novo->prox = aux;
    aux->ant->prox = novo;
    aux->ant = novo;

    return 1;
}

int lista_remove_inicio(Lista *li){

    if(li == NULL) return LISTA_INVALIDA;
    if(li->head == NULL) return LISTA_VAZIA;

    if(li->head == li->tail){
        free(li->head);
        li->head = NULL;
        li->tail = NULL;
        return 1;
    }

    no *aux = li->head->prox;
    free(li->head);
    aux->ant = NULL;
    li->head = aux;

    return 1;
}

int lista_remove_final(Lista *li){

    if(li == NULL) return LISTA_INVALIDA;
    if(li->head == NULL) return LISTA_VAZIA;

    if(li->head == li->tail){
        free(li->head);
        li->head = NULL;
        li->tail = NULL;
        return 1;
    }

    no *aux = li->tail->ant;
    free(li->tail);
    aux->prox = NULL;
    li->tail = aux;

    return 1;
}

int lista_remove_meio(Lista *li, int mat){

    if(li == NULL) return LISTA_INVALIDA;
    if(li->head == NULL) return LISTA_VAZIA;


    no *aux = li->head;

    while(aux != NULL && aux->al.matricula != mat){
        aux = aux->prox;
    }

    if(aux == NULL){
        return 0;
    }

    if(aux == li->head){
        return lista_remove_inicio(li);
    }

    if(aux == li->tail){
       return lista_remove_final(li);
    }

    aux->ant->prox = aux->prox;
    aux->prox->ant = aux->ant;
    free(aux);
    return 1;
}

int lista_consulta_matricula(Lista *li, struct aluno *al, int mat){

    if(li == NULL) return LISTA_INVALIDA;
    if(li->head == NULL) return LISTA_VAZIA;

    no *aux = li->head;

    while(aux != NULL && aux->al.matricula != mat){
        aux = aux->prox;
    }

    if(aux == NULL){
        return 0;
    }
    else{
        *al = aux->al;
        return 1;
    }

}

int lista_consulta_posicao(Lista *li, struct aluno *al, int pos){

    if(li == NULL) return LISTA_INVALIDA;
    if(li->head == NULL) return LISTA_VAZIA;

    no *aux = li->head;
    int i = 1;

    while(aux != NULL && i != pos){
        aux = aux->prox;
        i++;
    }

    if(aux == NULL){
        return 0;
    }
    else{
        *al = aux->al;
        return 1;
    }

}

