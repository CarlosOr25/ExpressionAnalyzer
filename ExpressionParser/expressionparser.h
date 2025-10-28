#ifndef EXPRESSIONPARSER_H
#define EXPRESSIONPARSER_H
#include <string>
#include <cstddef>
#include <cctype>
#include <cstdlib>

#include "../VariableNode/variablenode.h"
#include "../NumberNode/numbernode.h"
#include "../BinaryNode/binarynode.h"

class Node;

class ExpressionParser {
    std::string s;
    std::size_t pos;
public:
    ExpressionParser(const std::string& str): s(str), pos(0) {}
    Node* parse();
private:
    void skip_spaces();
    char peek() const;
    char get();
    Node* parse_assignment();
    Node* parse_expr();
    Node* parse_term();
    Node* parse_factor();
    std::string parse_identifier();
    double parse_number();
};

// ---------- Inline implementation ----------

inline void ExpressionParser::skip_spaces() {
    while (pos < s.size() && isspace((unsigned char)s[pos])) pos++;
}

inline char ExpressionParser::peek() const {
    if (pos >= s.size()) return '\0'; return s[pos];
}

inline char ExpressionParser::get() {
    if (pos >= s.size()) return '\0'; return s[pos++];
}

inline std::string ExpressionParser::parse_identifier() {
    skip_spaces(); std::string id;
    while (pos < s.size() && (isalpha((unsigned char)s[pos]) || isdigit((unsigned char)s[pos]) || s[pos]=='_')) id.push_back(s[pos++]);
    return id;
}

inline double ExpressionParser::parse_number() {
    skip_spaces(); std::string num;
    while (pos < s.size() && (isdigit((unsigned char)s[pos]) || s[pos]=='.')) num.push_back(s[pos++]);
    return atof(num.c_str());
}

inline Node* ExpressionParser::parse() {
    pos = 0;
    return parse_assignment();
}

inline Node* ExpressionParser::parse_assignment() {
    size_t save = pos;
    std::string id = parse_identifier();
    skip_spaces();
    if (!id.empty() && peek() == '=') {
        get();
        Node* right = parse_expr();
        Node* left = new VariableNode(id);
        return new BinaryNode('=', left, right);
    }
    pos = save;
    return parse_expr();
}

inline Node* ExpressionParser::parse_expr() {
    Node* node = parse_term();
    while (true) {
        skip_spaces(); char c = peek();
        if (c == '+' || c == '-') { get(); Node* r = parse_term(); node = new BinaryNode(c, node, r); }
        else break;
    }
    return node;
}

inline Node* ExpressionParser::parse_term() {
    Node* node = parse_factor();
    while (true) {
        skip_spaces(); char c = peek();
        if (c == '*' || c == '/') { get(); Node* r = parse_factor(); node = new BinaryNode(c, node, r); }
        else break;
    }
    return node;
}

inline Node* ExpressionParser::parse_factor() {
    skip_spaces(); char c = peek();
    if (c == '(') { get(); Node* n = parse_assignment(); skip_spaces(); if (peek() == ')') get(); return n; }
    if (isalpha((unsigned char)c)) {
        std::string id = parse_identifier(); return new VariableNode(id);
    }
    double v = parse_number(); return new NumberNode(v);
}

#endif // EXPRESSIONPARSER_H