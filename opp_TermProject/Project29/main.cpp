#pragma once
#include "pgm.h"
#include "MySystem.h"


int main() {
	System*  pSystem = new System();
	pSystem->run();
	delete pSystem;

	return 0;
}