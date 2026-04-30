#pragma once
#include "Echipa.h"

typedef struct Node {
	Echipa* data;
	struct Node* next;
}Node;

typedef struct HashTable {
	int size;
	Node** buckets;
}HashTable;

HashTable initHashTable(int size);
int loadData(const char* filename, HashTable ht);
int hash(int size, const char* key);
void addToHashTable(HashTable ht, Echipa* echipa);
void printHashTable(HashTable ht);
void searchByKey(HashTable ht, char* country);
void deleteByCountry(HashTable* ht, const char* tara);
void searchByGroup(HashTable* ht, const char grupa);