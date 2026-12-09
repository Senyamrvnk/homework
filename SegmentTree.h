#pragma once
#include<bits/stdc++.h>
using namespace std;

class Node {
public:
    int l;
    int r;
    int value;
    int index;
    Node* left;
    Node* right;
    Node(int left_border, int right_border);
};

class SegmentTree {
private:
    Node* root;
    pair<int, int> combine(pair<int, int> a, pair<int, int> b); // объединение
    Node* build(vector<int>& a, int l, int r); // построение
    pair<int, int> query(Node* node, int l, int r); // запрос
    void update(Node* node, int pos, int val); // обновление
    void destroy(Node* node); // удаление всех узлов

public:
    SegmentTree(vector<int>& a, int n); // конструктор
    SegmentTree(const SegmentTree&) = delete;
    SegmentTree& operator=(const SegmentTree&) = delete;
    ~SegmentTree(); // деструктор
    pair<int, int> query(int l, int r); // запрос максимума
    void update(int pos, int val); // обновление элемента
};
