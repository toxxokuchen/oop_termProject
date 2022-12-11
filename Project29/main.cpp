#pragma once
#include "pgm.h"
#include "MySystem.h"


int main() {
	System*  pSystem = new System();
	cout << "\n\n   ===== Movie World =====" << endl;
	pSystem->run();
	delete pSystem;

	return 0;
}