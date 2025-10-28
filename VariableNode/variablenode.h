#ifndef VARIABLENODE_H
#define VARIABLENODE_H
#include "../Node/node.h"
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
    void collect_vars(NameList* list) const override { list->add_unique(name); }
};
#endif // VARIABLENODE_H