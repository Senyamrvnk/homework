#include "Trie.h"

Trie::Node::Node() {
    is_end = false;
    for (int i = 0; i < 26; i++) {
        children[i] = nullptr;
    }
}

int Trie::get_index(char c) {
    if (c < 'a' || c > 'z') {
        throw "Invalid character";
    }
    return c - 'a';
}

Trie::Trie() {
    root = new Node();
}

void Trie::insert(const string& word) {
    Node* v = root;
    for (char c : word) {
        int x = get_index(c);
        if (v->children[x] == nullptr) {
            v->children[x] = new Node();
        }
        v = v->children[x];
    }
    v->is_end = true;
}

bool Trie::search(const string& word) const {
    Node* v = root;
    for (char c : word) {
        int x = c - 'a';
        if (x < 0 || x >= 26) {
            throw "Invalid character";
        }
        if (v->children[x] == nullptr) {
            return false;
        }
        v = v->children[x];
    }
    return v->is_end;
}

bool Trie::startsWith(const string& prefix) const {
    Node* v = root;
    for (char c : prefix) {
        int x = c - 'a';
        if (x < 0 || x >= 26) {
            throw "Invalid character";
        }
        if (v->children[x] == nullptr) {
            return false;
        }
        v = v->children[x];
    }
    return true;
}

void Trie::destroy(Node* node) {
    if (node == nullptr) return;
    for (int i = 0; i < 26; i++) {
        destroy(node->children[i]);
    }
    delete node;
}

Trie::~Trie() {
    destroy(root);
}
