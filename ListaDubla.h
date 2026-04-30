#pragma once
#include "Package.h"


typedef struct Node {
	Package* data;
	struct Node* next;
	struct Node* prev;
}Node;

typedef struct {
	struct Node* head;
	struct Node* tail;
}List;

int loadData(const char* filename, List* list);
void addToBeginning(List* list, Package* p);
void addToEnd(List* list, Package* p);
void printList(List* list);
int countByName(List* list, const char* name);
void stergeRezolvate(List* list);