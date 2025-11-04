// ...existing code...
#ifndef VARIABLENODE_H
#define VARIABLENODE_H

#include "../Node/node.h"
// Incluir la definición completa de ArrayList para poder usar sus métodos
#include "../ArrayList/ArrayList.h"

#include <string>
#include <iostream>
using namespace std;

class VariableNode : public Node {
    string name;
public:
    VariableNode(const string& n): name(n) {}
    ~VariableNode() {}
    const string& get_name() const { return name; }
    void print(const string& indent = "") const override { cout << indent << name << endl; }
    double eval(Env* env) override {
        double v;
        if (env->get(name, v)) return v;
        cout << "Ingrese valor para " << name << ": ";
        if (!(cin >> v)) { cerr << "Entrada invalida\n"; return 0; }
        env->set(name, v);
        return v;
    }
    void collect_vars(ArrayList<string>* list) const override {
        if (!list) return;
        int n = list->size();
        bool found = false;
        for (int i = 0; i < n; ++i) {
            if (list->get(i) == name) { found = true; break; }
        }
        if (!found) list->add(name);
    }
};

#endif // VARIABLENODE_H