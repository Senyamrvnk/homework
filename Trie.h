#pragma once
#include <bits/stdc++.h>
using namespace std;

class Trie {
private:
    struct Node {
        Node* children[26];
        bool is_end;
        Node();
    };
    Node* root;
    void destroy(Node* node); // удаление всех узлов
    int get_index(char c); // получение индекса символа

public:
    Trie(); // конструктор
    ~Trie(); // деструктор
    Trie(const Trie&) = delete;
    Trie& operator=(const Trie&) = delete;
    void insert(const string& word); // добавление слова
    bool search(const string& word) const; // поиск слова
    bool startsWith(const string& prefix) const; // поиск префикса
};
