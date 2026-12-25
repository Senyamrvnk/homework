#pragma once

template <typename K, typename V>
class AdvancedMap {
private:
    struct Node {
        K key;
        V value;
        Node* next;
        Node* left;
        Node* right;
        Node(const K& key, const V& value)
            : key(key), value(value),
              next(nullptr), left(nullptr), right(nullptr) {}
    };
    struct Bucket {
        Node* head;
        Node* root;
        bool isTree;
        int count;
        Bucket()
            : head(nullptr), root(nullptr), isTree(false), count(0) {}
    };
    Bucket* buckets;
    int bucketCount;
    int count;
    int get_bucket_index(const K& key) const;
    double load_factor() const;
    bool contains_in_bucket(const Bucket& bucket, const K& key) const;
    void insert_tree(Node*& root, Node* newNode);
    void remove_tree_node(Node*& root, const K& key);
    void convert_list_to_tree(Bucket& bucket);
    void convert_tree_to_list(Bucket& bucket);
    void tree_to_list(Node* node, Node*& listHead);
    void clear_tree(Node* node);
    void clear_bucket(Bucket& bucket);
    void insert_rehashed(const K& key, const V& value);
    void rehash_tree(const Node* node);
    void rehash();

public:
    AdvancedMap();
    ~AdvancedMap();
    void insert(const K& key, const V& value);
    V get(const K& key) const;
    void remove(const K& key);
    void update(const K& key, const V& value);
    bool contains(const K& key) const;
    void clear();
    int size() const;
};