#ifndef SYMBOLS_H
#define SYMBOLS_H

#include <string>
#include <map>
#include "listing.h"
#include "types.h"
using namespace std;

template <typename T>
class Symbols {
public:
    void insert(string name, T value) { table[name] = value; }

    T find(string name, string context) {
        if (table.find(name) == table.end()) {
            appendError(UNDECLARED, "Undeclared " + context + " " + name);
            return MISMATCH;
        }
        return table[name];
    }

    bool contains(string name) const { return table.find(name) != table.end(); }

private:
    map<string, T> table;
};

#endif
