#ifndef NAMELIST_H
#define NAMELIST_H

#include <iostream>
#include <string>
#include "../ArrayList/ArrayList.h"

using namespace std;

class NameList {
    ArrayList<string> data;
public:
    NameList() {}
    ~NameList() {}

    bool contains(const string& name) const {
        int n = data.size();
        for (int i = 0; i < n; ++i) {
            if (data.get(i) == name) return true;
        }
        return false;
    }

    void add_unique(const string& name) {
        if (!contains(name)) data.add(name);
    }

    void remove(const string& name) {
        int n = data.size();
        for (int i = 0; i < n; ++i) {
            if (data.get(i) == name) { data.remove(i); return; }
        }
    }

    void print() const {
        int n = data.size();
        for (int i = 0; i < n; ++i) cout << data.get(i) << " ";
        cout << endl;
    }

};

#endif // NAMELIST_H
