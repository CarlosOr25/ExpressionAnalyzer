// ...existing code...
#ifndef NODE_H
#define NODE_H
#include <string>
#include <iostream>
#include "../Env/env.h"

// Evitar inclusión circular: solo declarar la plantilla ArrayList aquí
template<typename T> class ArrayList;

using namespace std;

class Node {
public:
    virtual ~Node() {}
    virtual void print(const string& indent = "") const = 0;
    virtual double eval(Env* env) = 0;
    virtual void collect_vars(ArrayList<string>* list) const = 0;
};

#endif // NODE_H
// ...existing code...