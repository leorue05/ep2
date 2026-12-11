#include "indice.h"
#include "ocorrencias.h"
#include "utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void inicializa_indice(Indice *indice) {
	if (indice == NULL) {return;}

	indice->entradas = NULL;
	indice->n = 0;
	indice->capacidade = 0;
}

int busca_palavra(Indice *indice, char *palavra) {
	if (indice == NULL || palavra == NULL || indice->entradas == NULL) {return -1;}

	int i = 0;
	while (i < indice->n) {
		if (strcmp(indice->entradas[i].palavra, palavra) == 0) {return i;}
		i++;
	}

    return -1; /* Stub: nenhuma palavra e encontrada por enquanto. */
}

void insere_palavra(Indice *indice, char *palavra, int linha) {
	if (indice == NULL || palavra == NULL) {return;}

	int chk = busca_palavra(indice, palavra);

	if (chk != -1) {
	    indice->entradas[chk].frequencia += 1;
	    registra_ocorrencia(&indice->entradas[chk].ocorrencias, linha);
	    return;
	}
	if (indice->entradas == NULL || indice->capacidade == 0) {
	    indice->capacidade = CAPACIDADE_INICIAL;
	    indice->entradas = malloc_safe((size_t)indice->capacidade * sizeof(Entrada));
	    indice->n = 0;
	}
	else{
		indice->capacidade *= 2;
		indice->entradas = realloc_safe(indice->entradas, (size_t)indice->capacidade * sizeof(Entrada));
	}
	Entrada *plvr = &indice->entradas[indice->n];
	plvr->palavra = copia_string(palavra);
	plvr->frequencia = 1;
	inicializa_ocorrencias(&plvr->ocorrencias);
	registra_ocorrencia(&plvr->ocorrencias, linha);

}

/* FORNECIDA: nao modificar. */
void imprime_indice(Indice *indice) {
    for (int i = 0; i < indice->n; i++) {
        Entrada *ent = &indice->entradas[i];
        printf("[%s]: %d ocorrencias \n", ent->palavra, ent->frequencia);
        printf("\t");
        imprime_ocorrencias(&ent->ocorrencias);
    }
}

void libera_indice(Indice *indice) {
	if (indice == NULL) {
	        return;
	    }

	for (int i = 0; i < indice->n; i++) {
		free(indice->entradas[i].palavra);
		libera_ocorrencias(&indice->entradas[i].ocorrencias);
	}

	free(indice->entradas);
	indice->entradas = NULL;
	indice->n = 0;
	indice->capacidade = 0;

}

void remove_linha(Indice *indice, int linha) {
	if (indice == NULL || indice->entradas == NULL) {return;}

	for (int i = 0; i < indice->n; i++) {
		int removidas = remove_ocorrencia(&indice->entradas[i].ocorrencias, linha);
		if (removidas > 0) {
			indice->entradas[i].frequencia -= removidas;
			if (indice->entradas[i].frequencia <= 0) {
				free(indice->entradas[i].palavra);
				libera_ocorrencias(&indice->entradas[i].ocorrencias);

				for (int j = i; j < indice->n - 1; j++) {
					indice->entradas[j] = indice->entradas[j + 1];
				}

				indice->n -= 1;
				i -= 1;
			}
		}
	}

}
