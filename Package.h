#pragma once

typedef struct Package {
	int id;
	char* name;
	float scor;
	char rezolvat;
}Package;

void printPackage(Package* p);