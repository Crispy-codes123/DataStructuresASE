#include <stdio.h>
#include "HashTable.h"
#include "Echipa.h"

int main() {
	HashTable ht = initHashTable(47);

	loadData("echipe.csv", ht);

	printHashTable(ht);

	printf("\n\n===================\n");

	searchByKey(ht, "Germany");
	searchByGroup(&ht, 'E');


	return 0;
}