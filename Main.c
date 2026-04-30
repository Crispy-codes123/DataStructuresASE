#include "Package.h"
#include "ListaDubla.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {

	List* lista = malloc(sizeof(List));
	lista->head = NULL;
	lista->tail = NULL;

	int x = loadData("date.csv", lista);
	printf("\n%d\n\n", x);

	printList(lista);

	printf("\n\n=============================\n\n");

	int y = countByName(lista, "Vlad Iancu");
	printf("\n%d\n", y);

	stergeRezolvate(lista);

	printList(lista);
	return 0;
}