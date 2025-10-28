#ifndef NAMELIST_H
#define NAMELIST_H

#include <iostream>

using namespace std;

class NameList {
    struct Item { string name; Item* next; Item(const string& n, Item* nx): name(n), next(nx) {} };
    Item* head;
public:
    NameList(): head(nullptr) {}
    ~NameList() {
        Item* it = head;
        while (it) { Item* nxt = it->next; delete it; it = nxt; }
    }
    bool contains(const string& name) const {
        Item* it = head;
        while (it) { if (it->name == name) return true; it = it->next; }
        return false;
    }
    void add_unique(const string& name) {
        if (contains(name)) return;
        head = new Item(name, head);
    }
    void remove(const string& name) {
        Item* it = head; Item* prev = nullptr;
        while (it) {
            if (it->name == name) {
                if (prev) prev->next = it->next; else head = it->next;
                delete it; return;
            }
            prev = it; it = it->next;
        }
    }
    void print() const {
        Item* it = head;
        while (it) { cout << it->name << " "; it = it->next; }
        cout << endl;
    }
    Item* first() const { return head; }
};

#endif // NAMELIST_H