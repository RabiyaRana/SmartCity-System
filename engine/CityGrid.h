#pragma once

#include <iostream>
#include <string>

#include "Junction.h"
#include "Incident.h"
#include "PriorityComparator.h"

#include "AVL.h"
#include "BST.h"
#include "HashMap.h"
#include "MaxHeap.h"

// free function used as the heap comparator
bool higherPriority(Incident* a, Incident* b);

// Owns the four structures and keeps them synchronized.
class CityGrid {

    AVL<int, Junction>      junctions;   // junction directory
    BST<int, Incident*>     incidents;   // registry, OWNS the Incident objects
    HashMap<int, Incident*> index;       // fast lookup by id
    MaxHeap<Incident*>      desk;        // PENDING incidents by priority

    void execute(const std::string* tok, int n, int lineNo);
    void closeIncident(int id);          // heap (if pending) + hash + BST

public:
    CityGrid() : desk(higherPriority) {}

    void loadJunctions(const std::string& fileName, std::istream& in);
    void loadIncidents(const std::string& fileName, std::istream& in);
    void runScript(std::istream& in);
};