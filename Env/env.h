#ifndef ENV_H
#define ENV_H

#include <string>
#include <iostream>
using namespace std;

class Env {
    struct Var { string name; double value; Var* next; Var(const string& n, double v, Var* nx): name(n), value(v), next(nx) {} };
    Var* head;
public:
    Env(): head(nullptr) {}
    ~Env() {
        Var* v = head;
        while (v) { Var* n = v->next; delete v; v = n; }
    }
    void set(const string& name, double value) {
        Var* v = head;
        while (v) { if (v->name == name) { v->value = value; return; } v = v->next; }
        head = new Var(name, value, head);
    }
    bool get(const string& name, double& out) const {
        Var* v = head;
        while (v) { if (v->name == name) { out = v->value; return true; } v = v->next; }
        return false;
    }
    void print_all() const {
        Var* v = head;
        while (v) { cout << v->name << " = " << v->value << endl; v = v->next; }
    }
};

#endif // ENV_H