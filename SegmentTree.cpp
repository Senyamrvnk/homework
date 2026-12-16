#include "SegmentTree.h"
#include <bits/stdc++.h>
using namespace std;

Node::Node(int left_border, int right_border) {
    l = left_border;
    r = right_border;
    value = 0;
    index = -1;
    left = nullptr;
    right = nullptr;
}

pair<int, int> SegmentTree::combine(pair<int, int> a, pair<int, int> b) {
    if (a.first >= b.first) {
        return a;
    }
    return b;
}

Node* SegmentTree::build(vector<int>& a, int l, int r) {
    Node* node = new Node(l, r);
    if (l == r) {
        node->value = a[l];
        node->index = l;
        return node;
    }
    int mid = (l + r) / 2;
    node->left = build(a, l, mid);
    node->right = build(a, mid + 1, r);
    pair<int, int> result = combine(
        {node->left->value, node->left->index},
        {node->right->value, node->right->index}
    );
    node->value = result.first;
    node->index = result.second;
    return node;
}

pair<int, int> SegmentTree::query(Node* node, int l, int r) {
    if (l <= node->l && node->r <= r) {
        return {node->value, node->index};
    }
    int mid = (node->l + node->r) / 2;
    if (r <= mid) {
        return query(node->left, l, r);
    }
    if (l > mid) {
        return query(node->right, l, r);
    }
    pair<int, int> a = query(node->left, l, r);
    pair<int, int> b = query(node->right, l, r);
    return combine(a, b);
}

void SegmentTree::update(Node* node, int pos, int val) {
    if (node->l == node->r) {
        node->value = val;
        node->index = pos;
        return;
    }
    int mid = (node->l + node->r) / 2;
    if (pos <= mid) {
        update(node->left, pos, val);
    } else {
        update(node->right, pos, val);
    }
    pair<int, int> result = combine(
        {node->left->value, node->left->index},
        {node->right->value, node->right->index}
    );
    node->value = result.first;
    node->index = result.second;
}

void SegmentTree::destroy(Node* node) {
    if (node == nullptr) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

SegmentTree::SegmentTree(vector<int>& a, int n) {
    if (n <= 0 || a.size() <= n) {
        throw "Invalid array size";
    }
    root = build(a, 1, n);
}

SegmentTree::~SegmentTree() {
    destroy(root);
}

pair<int, int> SegmentTree::query(int l, int r) {
    if (l < 1 || r > root->r || l > r) {
        throw "Invalid query range";
    }
    return query(root, l, r);
}

void SegmentTree::update(int pos, int val) {
    if (pos < 1 || pos > root->r) {
        throw "Invalid position";
    }
    update(root, pos, val);
}
