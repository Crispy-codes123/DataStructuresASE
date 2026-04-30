#include "HashTable.h"
#include "Echipa.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

HashTable initHashTable(int size)
{
	HashTable ht;
	ht.size = size;
	ht.buckets = malloc(size * sizeof(Node*));

	for (int i = 0; i < size; i++) {
		ht.buckets[i] = NULL;
	}
	return ht;
}

int loadData(const char* filename, HashTable ht){
	FILE* f = fopen(filename, "r");

	if (f == NULL) {
		printf("\nEroare la deschiderea fisierului");
		return -1;
	}

	char line[256];
	int count = 0;

	while (fgets(line, sizeof(line), f)) {

		Echipa* echipa = malloc(sizeof(Echipa));

		char* token;
		token = strtok(line, ",");
		echipa->tara = malloc(strlen(token) + 1);
		strcpy(echipa->tara, token);

		token = strtok(NULL, ",");
		echipa->grupa = token[0];

		token = strtok(NULL, "\n");
		echipa->meciuri = atoi(token);

		addToHashTable(ht, echipa);
		count++;
	}
	fclose(f);
	return count;
}

int hash(int size, const char* key)
{
	int sum = 0;
	for (int i = 0; i < strlen(key); i++) {
		sum += key[i];
	}
	return sum % size;
}

void addToHashTable(HashTable ht, Echipa* echipa){
	int position = hash(ht.size, echipa->tara);

	Node* newNode = malloc(sizeof(Node));
	newNode->data = echipa;
	newNode->next = ht.buckets[position];
	
	ht.buckets[position] = newNode;
}

void printHashTable(HashTable* ht){
	for (int i = 0; i < ht->size; i++) {
		printf("\nBucket %d : \n", i);

		Node* aux = ht->buckets[i];
		while (aux != NULL) {
			printEchipe(aux->data);
			aux = aux->next;
		}
	}
}

void deleteByCountry(HashTable* ht, const char* tara) {
	int position = hash(ht->size, tara);

	Node* current = ht->buckets[position];
	Node* previous = NULL;

	while (current) {
		if (strcmp(current->data->tara, tara) == 0) {
			if (previous) {
				previous->next = current->next;
			}
			else {
				ht->buckets[position] = current->next;
			}

			free(current->data->tara);
			free(current->data);
			free(current);
			return;
		}
		previous = current;
		current = current->next;
	}
	printf("\nCountry not found");
}

void searchByGroup(HashTable* ht, const char grupa){
	for (int i = 0; i < ht->size; i++) {
		
		Node* current = ht->buckets[i];
		
		while (current != NULL) {
			if (current->data->grupa==grupa) {
				printEchipe(current->data);
			}
				current = current->next;
		}
	}
}

void searchByKey(HashTable ht, char* country) {
	int pos = hash(ht.size, country);

	Node* aux = ht.buckets[pos];

	while (aux != NULL) {
		if (strcmp(aux->data->tara, country)) {
			aux = aux->next;
		}
		else {
			printf("\nTara gasita!\n");
			printEchipe(aux->data);
			return;
		}
	}
}





