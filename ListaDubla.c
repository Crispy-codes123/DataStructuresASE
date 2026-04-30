#include "ListaDubla.h"
#include "Package.h"
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

int loadData(const char* filename, List* list)
{
	FILE* f = fopen(filename, "r");
	if (f == NULL) {
		printf("\nEroare la deschiderea fisierului");
		return -1;
	}

	char line[256];
	int count = 0;

	while (fgets(line, sizeof(line), f)) {

		Package* p = malloc(sizeof(Package));

		char* token = strtok(line, ",");
		p->id = atoi(token);

		token = strtok(NULL, ",");
		p->name = malloc(strlen(token) + 1);
		strcpy(p->name, token);

		token = strtok(NULL, ",");
		p->scor = atof(token);

		token = strtok(NULL, "\n");
		p->rezolvat = token[0];

		addToBeginning(list, p);
		count++;
	}
	return count;
}

void addToBeginning(List* list, Package* p)
{

	Node* newNode = malloc(sizeof(Node));
	newNode->data = p;
	
	if (list->head) {
		list->head->prev = newNode;
		newNode->next = list->head;
		newNode->prev = NULL;
		list->head = newNode;
	}
	else {
		list->head = newNode;
		list->tail = newNode;
		newNode->next = NULL;
		newNode->prev = NULL;
	}
}

void addToEnd(List* list, Package* p) {

	Node* newNode = malloc(sizeof(Node));
	newNode->data = p;

	if (list->head) {
		list->tail->next = newNode;
		newNode->prev = list->tail;
		newNode->next = NULL;
		list->tail = newNode;
	}
	else
		addToBeginning(list, p);
}

void printList(List* list){
	Node* aux = list->head;

	while (aux!=NULL) {
		printPackage(aux->data);
		aux = aux->next;
	}
}

int countByName(List* list, const char* name) {
	Node* aux = list->head;
	int cnt = 0;
	
	while (aux!=NULL) {
		if (strcmp(aux->data->name, name) == 0)
			cnt++;
		aux = aux->next;
	}
	return cnt;
}

void stergeRezolvate(List* list){
	Node* aux = list->head;

	while (aux) {
		if (aux->data->rezolvat == 'Y') {
			if (aux == list->head) {
				Node* toDelete = aux;
				aux = aux->next;
				aux->prev = NULL;
				list->head = aux;

				free(toDelete->data->name);
				free(toDelete->data);
				free(toDelete);

			}
			else {
				if (aux == list->tail) {
					Node* toDelete = aux;
					aux = aux->prev;
					aux->next = NULL;
					list->tail = aux;

					free(toDelete->data->name);
					free(toDelete->data);
					free(toDelete);
					return;
				}
				else
				{
					Node* toDelete = aux;

					aux->prev->next = aux->next;
					aux->next->prev = aux->prev;

					aux = aux->next;
					free(toDelete->data->name);
					free(toDelete->data);
					free(toDelete);

				}
			}
		}
		else {
			aux = aux->next;
		}
	}
}
