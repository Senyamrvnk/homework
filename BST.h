#pragma once

class BST {
private:
    struct Node {
        int value;
        int count;
        Node* left;
        Node* right;
        Node(int v);
    };
    Node* root = nullptr;
    int sz = 0;
    int unique_sz = 0;
    void destroy(Node* node); // удаление всех узлов
    Node* insert(Node* node, int value); // добавление
    bool contains(Node* node, int value); // поиск
    Node* find_min(Node* node); // поиск минимума
    Node* extract_min(Node* node); // получение минимума
    Node* erase_node(Node* node, int value); // удаление узла
    void print(Node* node); // вывод дерева

public:
    ~BST();
    void insert(int value); // добавление
    bool contains(int value); // поиск
    void erase(int value); // удаление
    int size(); // длина
    int unique_size(); // количество уникальных
    void print(); // вывод
};