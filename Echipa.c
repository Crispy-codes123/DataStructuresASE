#include "Echipa.h"
#include <stdlib.h>
#include <stdio.h>

void printEchipe(const Echipa* echipa)
{
	printf("\n Tara : %s , Grupa : %c , Meciuri : %d ", echipa->tara, echipa->grupa, echipa->meciuri);
}
