#include "env.h"
#include <iostream>

using namespace std;

Env::~Env() {
    Var* v = head;
    while (v) { Var* n = v->next; delete v; v = n; }
}

void Env::set(const string& name, double value) {
    Var* v = head;
    while (v) { if (v->name == name) { v->value = value; return; } v = v->next; }
    head = new Var(name, value, head);
}

bool Env::get(const string& name, double& out) const {
    Var* v = head;
    while (v) { if (v->name == name) { out = v->value; return true; } v = v->next; }
    return false;
}

void Env::print_all() const {
    Var* v = head;
    while (v) { cout << v->name << " = " << v->value << endl; v = v->next; }
}