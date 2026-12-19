#include "SimpleMap.h"
#include <bits/stdc++.h>
using namespace std;

template <typename K, typename V>
SimpleMap<K, V>::SimpleMap() {
    head = nullptr;
    count = 0;
}

template <typename K, typename V>
SimpleMap<K, V>::~SimpleMap() {
    clear();
}

template <typename K, typename V>
void SimpleMap<K, V>::insert(const K& key, const V& value) {
    if (contains(key)) {
        throw invalid_argument("Key already exists");
    }
    Node* newNode = new Node(key, value);
    newNode->next = head;
    head = newNode;
    count++;
}

template <typename K, typename V>
V SimpleMap<K, V>::get(const K& key) const {
    Node* current = head;
    while (current != nullptr) {
        if (current->key == key) {
            return current->value;
        }
        current = current->next;
    }
    throw out_of_range("Key not found");
}

template <typename K, typename V>
void SimpleMap<K, V>::remove(const K& key) {
    Node* current = head;
    Node* previous = nullptr;
    while (current != nullptr) {
        if (current->key == key) {
            if (previous == nullptr) {
                head = current->next;
            } else {
                previous->next = current->next;
            }
            delete current;
            count--;
            return;
        }
        previous = current;
        current = current->next;
    }
    throw out_of_range("Key not found");
}

template <typename K, typename V>
void SimpleMap<K, V>::update(const K& key, const V& value) {
    Node* current = head;
    while (current != nullptr) {
        if (current->key == key) {
            current->value = value;
            return;
        }
        current = current->next;
    }
    throw out_of_range("Key not found");
}

template <typename K, typename V>
bool SimpleMap<K, V>::contains(const K& key) const {
    Node* current = head;
    while (current != nullptr) {
        if (current->key == key) {
            return true;
        }
        current = current->next;
    }
    return false;
}

template <typename K, typename V>
void SimpleMap<K, V>::clear() {
    while (head != nullptr) {
        K key = head->key;
        remove(key);
    }
}

template <typename K, typename V>
int SimpleMap<K, V>::size() const {
    return count;
}
template class SimpleMap<string, int>; /* аналогично прошлой задаче, насколько я понял
разделить на модули не указывая конкретные типы у класса невозможно,
поэтому я написал одну пару, вместо <string, int> опять же можно написать любые 2 типа*/