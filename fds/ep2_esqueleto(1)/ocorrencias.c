#include "ocorrencias.h"
#include "utils.h"

#include <stdio.h>
#include <stdlib.h>

void inicializa_ocorrencias(ListaOcorrencias *lista) {
	if (lista == NULL) {return;}
	    lista->inicio = NULL;
	    lista->fim = NULL;
}

void registra_ocorrencia(ListaOcorrencias *lista, int linha) {
	if (lista == NULL) {
	        return;
	    }

	    if (lista->fim != NULL && lista->fim->linha == linha) {
	        lista->fim->quantidade += 1;
	        return;
	    }

	    NoOcorrencia *novo = malloc_safe(sizeof(NoOcorrencia));
	    novo->linha = linha;
	    novo->quantidade = 1;
	    novo->prox = NULL;

	    if (lista->fim == NULL) {
	        lista->inicio = novo;
	        lista->fim = novo;
	    } else {
	        lista->fim->prox = novo;
	        lista->fim = novo;
	    }

}

int remove_ocorrencia(ListaOcorrencias *lista, int linha) {
	if (lista == NULL || lista->inicio == NULL) {
	        return 0;
	    }

	    NoOcorrencia *anterior = NULL;
	    NoOcorrencia *atual = lista->inicio;

	    while (atual != NULL && atual->linha != linha) {
	        anterior = atual;
	        atual = atual->prox;
	    }

	    if (atual == NULL) {
	        return 0;
	    }

	    int qtd_removida = atual->quantidade;

	    if (anterior == NULL) {
	        lista->inicio = atual->prox;
	    } else {
	        anterior->prox = atual->prox;
	    }

	    if (atual == lista->fim) {
	        lista->fim = anterior;
	    }

	    free(atual);
	    return qtd_removida;
}

NoOcorrencia *primeira_ocorrencia(ListaOcorrencias *lista) {
	if (lista == NULL) {return NULL;}
	return lista->inicio;
}

void libera_ocorrencias(ListaOcorrencias *lista) {
	if (lista == NULL) {
	        return;
	    }

	    NoOcorrencia *atual = lista->inicio;
	    while (atual != NULL) {
	        NoOcorrencia *prox = atual->prox;
	        free(atual);
	        atual = prox;
	    }

	    lista->inicio = NULL;
	    lista->fim = NULL;

}

/* FORNECIDA: nao modificar. */
void imprime_ocorrencias(ListaOcorrencias *lista) {
    NoOcorrencia *p = primeira_ocorrencia(lista);

    if (p != NULL) {
        printf("L:%d (x%d)", p->linha, p->quantidade);
        p = p->prox;
    }

    while (p != NULL) {
        printf(" -> L:%d (x%d)", p->linha, p->quantidade);
        p = p->prox;
    }

    printf("\n");
}
