#include "binarynode.h"
#include "variablenode.h"
using namespace std;

BinaryNode::~BinaryNode() { delete left; delete right; }

void BinaryNode::print(const string& indent) const {
    cout << indent << op << endl;
    if (left) left->print(indent + "  |");
    if (right) right->print(indent + "  |");
}

double BinaryNode::eval(Env* env) {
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

void BinaryNode::collect_vars(NameList* list) const {
    if (left) left->collect_vars(list);
    if (right) right->collect_vars(list);
}

char BinaryNode::get_op() const { 
    return op; 
}

Node* BinaryNode::get_left() const {
     return left; 
    }

Node* BinaryNode::get_right() const {
     return right; 
    }
