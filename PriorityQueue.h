#pragma once

template <typename T, typename P>
class PriorityQueue {
private:
    struct Node {
        T value;
        P priority;
        Node() : value(), priority() {}
        Node(const T& value, const P& priority)
            : value(value), priority(priority) {}
    };
    Node* heap;
    int size;
    int capacity;
    void resize();
    void sift_up(int index);
    void sift_down(int index);
    void build_heap();
    bool is_empty() const;
public:
    PriorityQueue();
    ~PriorityQueue();
    T get_max() const;
    void insert(const T& value, const P& priority);
    T extract_max();
    void delete_max();
    void merge(const PriorityQueue& another_queue);
};