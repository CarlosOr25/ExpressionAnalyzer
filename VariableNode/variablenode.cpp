#include "variablenode.h"
#include <iostream>
using namespace std;

void VariableNode::print(const string& indent) const {
     cout << indent << name << endl;
     }

double VariableNode::eval(Env* env) {
    double v;
    if (env->get(name, v)) return v;
    cout << "Ingrese valor para " << name << ": ";
    if (!(cin >> v)) { cerr << "Entrada invalida\n"; return 0; }
    env->set(name, v);
    return v;
}

void VariableNode::collect_vars(NameList* list) const {
     list->add_unique(name); 
    }