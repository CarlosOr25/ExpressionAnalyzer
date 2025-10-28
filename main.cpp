// main.cpp
#include "Env/env.h"
#include "ExpressionParser/expressionparser.h"
#include "Node/node.h"

#include <iostream>
#include <string>

using std::cout;
using std::cin;
using std::getline;
using std::string;

int main() {
    cout << "Ingrese expresion: ";
    string line;
    getline(cin, line);
    if (line.empty()) return 0;

    ExpressionParser p(line);
    Node* root = p.parse();

    Env env;
    double result = root->eval(&env);

    cout << "Resultado: " << result << "\n";
    cout << "Entorno:\n";
    env.print_all();

    delete root;
    return 0;
}
