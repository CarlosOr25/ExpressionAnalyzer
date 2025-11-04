#ifndef NUMBERNODE_H
#define NUMBERNODE_H
#include "../Node/node.h"
class NumberNode : public Node {
    double value;
public:
    NumberNode(double v): value(v) {}
    ~NumberNode() {}
    void print(const string& indent = "") const override { cout << indent << value << endl; }
    double eval(Env* /*env*/) override { return value; }
    void collect_vars(ArrayList<string>* /*list*/) const override { }
};
#endif // NUMBERNODE_H