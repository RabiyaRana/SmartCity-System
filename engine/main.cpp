#include <iostream>
#include <fstream>
#include "CityGrid.h"
using namespace std;

int main(int argc, char** argv) {
    if (argc != 4) {
        cout << "USAGE: citygrid <junctions file> <incidents file> <script file>\n";
        return 1;
    }
    ifstream jf(argv[1]);
    if (!jf) { cout << "FATAL: cannot open " << argv[1] << "\n"; return 1; }
    ifstream inf(argv[2]);
    if (!inf) { cout << "FATAL: cannot open " << argv[2] << "\n"; return 1; }
    ifstream sf(argv[3]);
    if (!sf) { cout << "FATAL: cannot open " << argv[3] << "\n"; return 1; }

    CityGrid grid;                       // destructors free everything on return
    grid.loadJunctions(argv[1], jf);
    grid.loadIncidents(argv[2], inf);
    grid.runScript(sf);
    return 0;
}
