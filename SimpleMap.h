#pragma once

template <typename K, typename V>
class SimpleMap {
private:
    struct Node {
        K key;
        V value;
        Node* next;
        Node(const K& key, const V& value)
            : key(key), value(value), next(nullptr) {}
    };
    Node* head;
    int count;

public:
    SimpleMap();
    ~SimpleMap();
    void insert(const K& key, const V& value);
    V get(const K& key) const;
    void remove(const K& key);
    void update(const K& key, const V& value);
    bool contains(const K& key) const;
    void clear();
    int size() const;
};