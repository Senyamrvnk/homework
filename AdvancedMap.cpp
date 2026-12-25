#include "AdvancedMap.h"
#include <bits/stdc++.h>
using namespace std;

template <typename K, typename V>
AdvancedMap<K, V>::AdvancedMap() {
    bucketCount = 8;
    count = 0;
    buckets = new Bucket[bucketCount];
}

template <typename K, typename V>
AdvancedMap<K, V>::~AdvancedMap() {
    clear();
    delete[] buckets;
}

template <typename K, typename V>
int AdvancedMap<K, V>::get_bucket_index(const K& key) const {
    return static_cast<int>(
        hash<K>{}(key) % bucketCount
    );
}

template <typename K, typename V>
double AdvancedMap<K, V>::load_factor() const {
    return static_cast<double>(count) / bucketCount;
}

template <typename K, typename V>
bool AdvancedMap<K, V>::contains_in_bucket(
    const Bucket& bucket, const K& key
) const {
    if (bucket.isTree) {
        Node* current = bucket.root;
        while (current != nullptr) {
            if (current->key == key) {
                return true;
            }
            if (key < current->key) {
                current = current->left;
            } else {
                current = current->right;
            }
        }
    } else {
        Node* current = bucket.head;
        while (current != nullptr) {
            if (current->key == key) {
                return true;
            }
            current = current->next;
        }
    }
    return false;
}

template <typename K, typename V>
void AdvancedMap<K, V>::insert_tree(Node*& root, Node* newNode) {
    if (root == nullptr) {
        root = newNode;
        return;
    }
    if (newNode->key < root->key) {
        insert_tree(root->left, newNode);
    } else {
        insert_tree(root->right, newNode);
    }
}

template <typename K, typename V>
void AdvancedMap<K, V>::remove_tree_node(Node*& root, const K& key) {
    if (root == nullptr) {
        return;
    }
    if (key < root->key) {
        remove_tree_node(root->left, key);
    } else if (root->key < key) {
        remove_tree_node(root->right, key);
    } else {
        if (root->left == nullptr) {
            Node* temp = root;
            root = root->right;
            delete temp;
        } else if (root->right == nullptr) {
            Node* temp = root;
            root = root->left;
            delete temp;
        } else {
            Node* successor = root->right;
            while (successor->left != nullptr) {
                successor = successor->left;
            }
            K successorKey = successor->key;
            root->key = successor->key;
            root->value = successor->value;
            remove_tree_node(root->right, successorKey);
        }
    }
}

template <typename K, typename V>
void AdvancedMap<K, V>::convert_list_to_tree(Bucket& bucket) {
    Node* current = bucket.head;
    bucket.head = nullptr;
    bucket.root = nullptr;
    while (current != nullptr) {
        Node* next = current->next;
        current->next = nullptr;
        current->left = nullptr;
        current->right = nullptr;
        insert_tree(bucket.root, current);
        current = next;
    }
    bucket.isTree = true;
}

template <typename K, typename V>
void AdvancedMap<K, V>::tree_to_list(Node* node, Node*& listHead) {
    if (node == nullptr) {
        return;
    }
    Node* left = node->left;
    Node* right = node->right;
    tree_to_list(left, listHead);
    tree_to_list(right, listHead);
    node->left = nullptr;
    node->right = nullptr;
    node->next = listHead;
    listHead = node;
}

template <typename K, typename V>
void AdvancedMap<K, V>::convert_tree_to_list(Bucket& bucket) {
    bucket.head = nullptr;
    tree_to_list(bucket.root, bucket.head);
    bucket.root = nullptr;
    bucket.isTree = false;
}

template <typename K, typename V>
void AdvancedMap<K, V>::clear_tree(Node* node) {
    if (node == nullptr) {
        return;
    }
    clear_tree(node->left);
    clear_tree(node->right);
    delete node;
}

template <typename K, typename V>
void AdvancedMap<K, V>::clear_bucket(Bucket& bucket) {
    if (bucket.isTree) {
        clear_tree(bucket.root);
    } else {
        Node* current = bucket.head;
        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
    }
    bucket.head = nullptr;
    bucket.root = nullptr;
    bucket.isTree = false;
    bucket.count = 0;
}

template <typename K, typename V>
void AdvancedMap<K, V>::insert_rehashed(const K& key, const V& value) {
    int index = get_bucket_index(key);
    Bucket& bucket = buckets[index];
    Node* newNode = new Node(key, value);
    if (bucket.isTree) {
        insert_tree(bucket.root, newNode);
    } else {
        newNode->next = bucket.head;
        bucket.head = newNode;
    }
    bucket.count++;
    count++;
    if (!bucket.isTree && bucket.count > 8) {
        convert_list_to_tree(bucket);
    }
}

template <typename K, typename V>
void AdvancedMap<K, V>::rehash_tree(const Node* node) {
    if (node == nullptr) {
        return;
    }
    insert_rehashed(node->key, node->value);
    rehash_tree(node->left);
    rehash_tree(node->right);
}

template <typename K, typename V>
void AdvancedMap<K, V>::rehash() {
    Bucket* oldBuckets = buckets;
    int oldBucketCount = bucketCount;
    bucketCount *= 2;
    buckets = new Bucket[bucketCount];
    count = 0;
    for (int i = 0; i < oldBucketCount; i++) {
        if (oldBuckets[i].isTree) {
            rehash_tree(oldBuckets[i].root);
        } else {
            Node* current = oldBuckets[i].head;
            while (current != nullptr) {
                insert_rehashed(current->key, current->value);
                current = current->next;
            }
        }
    }
    for (int i = 0; i < oldBucketCount; i++) {
        clear_bucket(oldBuckets[i]);
    }
    delete[] oldBuckets;
}

template <typename K, typename V>
void AdvancedMap<K, V>::insert(const K& key, const V& value) {
    if (contains(key)) {
        throw invalid_argument("Key already exists");
    }
    int index = get_bucket_index(key);
    Bucket& bucket = buckets[index];
    Node* newNode = new Node(key, value);
    if (bucket.isTree) {
        insert_tree(bucket.root, newNode);
    } else {
        newNode->next = bucket.head;
        bucket.head = newNode;
    }
    bucket.count++;
    count++;
    if (!bucket.isTree && bucket.count > 8) {
        convert_list_to_tree(bucket);
    }
    if (load_factor() > 1.0) {
        rehash();
    }
}

template <typename K, typename V>
V AdvancedMap<K, V>::get(const K& key) const {
    int index = get_bucket_index(key);
    const Bucket& bucket = buckets[index];
    if (bucket.isTree) {
        Node* current = bucket.root;
        while (current != nullptr) {
            if (current->key == key) {
                return current->value;
            }
            if (key < current->key) {
                current = current->left;
            } else {
                current = current->right;
            }
        }
    } else {
        Node* current = bucket.head;
        while (current != nullptr) {
            if (current->key == key) {
                return current->value;
            }
            current = current->next;
        }
    }
    throw out_of_range("Key not found");
}

template <typename K, typename V>
void AdvancedMap<K, V>::remove(const K& key) {
    int index = get_bucket_index(key);
    Bucket& bucket = buckets[index];
    if (bucket.isTree) {
        if (!contains_in_bucket(bucket, key)) {
            throw out_of_range("Key not found");
        }
        remove_tree_node(bucket.root, key);
        bucket.count--;
        count--;
        if (bucket.count < 6) {
            convert_tree_to_list(bucket);
        }
        return;
    }
    Node* current = bucket.head;
    Node* previous = nullptr;
    while (current != nullptr) {
        if (current->key == key) {
            if (previous == nullptr) {
                bucket.head = current->next;
            } else {
                previous->next = current->next;
            }
            delete current;
            bucket.count--;
            count--;
            return;
        }
        previous = current;
        current = current->next;
    }
    throw out_of_range("Key not found");
}

template <typename K, typename V>
void AdvancedMap<K, V>::update(const K& key, const V& value) {
    int index = get_bucket_index(key);
    Bucket& bucket = buckets[index];
    if (bucket.isTree) {
        Node* current = bucket.root;
        while (current != nullptr) {
            if (current->key == key) {
                current->value = value;
                return;
            }
            if (key < current->key) {
                current = current->left;
            } else {
                current = current->right;
            }
        }
    } else {
        Node* current = bucket.head;
        while (current != nullptr) {
            if (current->key == key) {
                current->value = value;
                return;
            }
            current = current->next;
        }
    }
    throw out_of_range("Key not found");
}

template <typename K, typename V>
bool AdvancedMap<K, V>::contains(const K& key) const {
    int index = get_bucket_index(key);
    return contains_in_bucket(buckets[index], key);
}

template <typename K, typename V>
void AdvancedMap<K, V>::clear() {
    for (int i = 0; i < bucketCount; i++) {
        clear_bucket(buckets[i]);
    }
    count = 0;
}

template <typename K, typename V>
int AdvancedMap<K, V>::size() const {
    return count;
}

template class AdvancedMap<string, int>; /* аналогично другим кодам, тут можно было указать любую пару типов*/