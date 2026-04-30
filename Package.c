#include "Package.h"
#include <stdio.h>

void printPackage(Package* p)
{
	printf("\nID: %d, Nume: %s, Scor: %f, Rezolvat: %c ", p->id, p->name, p->scor, p->rezolvat);
}
