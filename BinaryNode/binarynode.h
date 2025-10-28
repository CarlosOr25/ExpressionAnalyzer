#ifndef BINARYNODE_H
#define BINARYNODE_H
#include "../Node/node.h"
#include "../VariableNode/variablenode.h"
#include <iostream>
using namespace std;

class BinaryNode : public Node {
    char op; // + - * / =
    Node* left;
    Node* right;
public:
    BinaryNode(char o, Node* l, Node* r): op(o), left(l), right(r) {}
    ~BinaryNode() { delete left; delete right; }
    void print(const string& indent = "") const override {
        cout << indent << op << endl;
        if (left) left->print(indent + "  |");
        if (right) right->print(indent + "  |");
    }
    double eval(Env* env) override {
        if (op == '=') {
            // left must be variable
            VariableNode* var = dynamic_cast<VariableNode*>(left);
            if (!var) { cerr << "Lado izquierdo no es variable en asignacion\n"; return 0; }
            double val = right->eval(env);
            env->set(var->get_name(), val);
            return val;
        }
        double a = left ? left->eval(env) : 0;
        double b = right ? right->eval(env) : 0;
        switch (op) {
            case '+': return a + b;
            case '-': return a - b;
            case '*': return a * b;
            case '/': return a / b;
        }
        return 0;
    }
    void collect_vars(NameList* list) const override {
        if (left) left->collect_vars(list);
        if (right) right->collect_vars(list);
    }
    char get_op() const { 
        return op; 
    }
    Node* get_left() const { 
        return left; 
    }
    Node* get_right() const { 
        return right; 
    }
};

#endif // BINARYNODE_H