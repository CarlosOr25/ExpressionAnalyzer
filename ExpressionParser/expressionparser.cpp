#include "expressionparser.h"
#include "variablenode.h"
#include "numbernode.h"
#include "binarynode.h"
#include<iostream>
#include<string>
using namespace std;

void ExpressionParser::skip_spaces() {
     while (pos < s.size() && isspace((unsigned char)s[pos])) pos++; 
    }

char ExpressionParser::peek() const {
     if (pos >= s.size()) return '\0'; return s[pos]; 
    }

char ExpressionParser::get() {
     if (pos >= s.size()) return '\0'; return s[pos++]; 
    }

string ExpressionParser::parse_identifier() {
    skip_spaces(); string id;
    while (pos < s.size() && (isalpha((unsigned char)s[pos]) || isdigit((unsigned char)s[pos]) || s[pos]=='_')) id.push_back(s[pos++]);
    return id;
}

double ExpressionParser::parse_number() {
    skip_spaces(); string num;
    while (pos < s.size() && (isdigit((unsigned char)s[pos]) || s[pos]=='.')) num.push_back(s[pos++]);
    return atof(num.c_str());
}

Node* ExpressionParser::parse() {
    pos = 0;
    return parse_assignment();
}

Node* ExpressionParser::parse_assignment() {
    // try parse left identifier then '=' else parse expr
    size_t save = pos;
    string id = parse_identifier();
    skip_spaces();
    if (!id.empty() && peek() == '=') {
        get();
        Node* right = parse_expr();
        Node* left = new VariableNode(id);
        return new BinaryNode('=', left, right);
    }
    pos = save; // reset
    return parse_expr();
}

Node* ExpressionParser::parse_expr() {
    Node* node = parse_term();
    while (true) {
        skip_spaces(); char c = peek();
        if (c == '+' || c == '-') { get(); Node* r = parse_term(); node = new BinaryNode(c, node, r); }
        else break;
    }
    return node;
}

Node* ExpressionParser::parse_term() {
    Node* node = parse_factor();
    while (true) {
        skip_spaces(); char c = peek();
        if (c == '*' || c == '/') { get(); Node* r = parse_factor(); node = new BinaryNode(c, node, r); }
        else break;
    }
    return node;
}

Node* ExpressionParser::parse_factor() {
    skip_spaces(); char c = peek();
    if (c == '(') { get(); Node* n = parse_assignment(); skip_spaces(); if (peek() == ')') get(); return n; }
    if (isalpha((unsigned char)c)) {
        string id = parse_identifier(); return new VariableNode(id);
    }
    // number
    double v = parse_number(); return new NumberNode(v);
}