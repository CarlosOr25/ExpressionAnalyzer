#include<iostream>
#include "namelist.h"
using namespace std;

NameList::~NameList() {
    Item* it = head;
    while (it) { 
        Item* nxt = it->next; delete it; it = nxt; 
    }
}

bool NameList::contains(const string& name) const {
    Item* it = head;
    while (it) { if (it->name == name) return true; it = it->next; }
    return false;
}

void NameList::add_unique(const string& name) {
    if (contains(name)) return;
    head = new Item(name, head);
}

void NameList::remove(const string& name) {
    Item* it = head; Item* prev = nullptr;
    while (it) {
        if (it->name == name) {
            if (prev) prev->next = it->next; else head = it->next;
            delete it; return;
        }
        prev = it; it = it->next;
    }
}

void NameList::print() const {
    Item* it = head;
    while (it) { cout << it->name << " "; it = it->next; }
    cout << endl;
}