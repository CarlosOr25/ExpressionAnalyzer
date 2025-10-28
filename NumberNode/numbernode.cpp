#include "numbernode.h"
#include <iostream>
using namespace std;

void NumberNode::print(const string& indent) const { 
    cout << indent << value << endl; 
}

double NumberNode::eval(Env* env) {
     return value; 
    }

void NumberNode::collect_vars(NameList* list) const { 
    (void)list; 
}