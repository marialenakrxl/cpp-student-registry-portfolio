// Semester coursework - student registry

#include "Foithtologio.h"
#include "NcursesUI.h"

#include <iostream>
#include <locale.h>

using namespace std;

int main() {
	
	setlocale(LC_ALL, "");

	try {
		Foithtologio f;

		NcursesUI ui(f);
		ui.run();

	} catch (const exception& e) {
		cerr << "Error: " << e.what() << endl;
		return 1;
	}
		return 0;
}