/* для реализации я выбрал бинарную кучу, потому что получение максимума выполняется
 за O(1), вставка и удаление за O(log n), объяединение двух очередей O(n) */

#include "PriorityQueue.h"
#include<bits/stdc++.h>
using namespace std;

template <typename T, typename P>
void PriorityQueue<T, P>::resize() {
    int new_capacity = capacity * 2;
    Node* new_heap = new Node[new_capacity];
    for (int i = 0; i < size; i++) {
        new_heap[i] = heap[i];
    }
    delete[] heap;
    heap = new_heap;
    capacity = new_capacity;
}

template <typename T, typename P>
void PriorityQueue<T, P>::sift_up(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (heap[index].priority <= heap[parent].priority) {
            break;
        }
        Node temp = heap[index];
        heap[index] = heap[parent];
        heap[parent] = temp;
        index = parent;
    }
}

template <typename T, typename P>
void PriorityQueue<T, P>::sift_down(int index) {
    while (true) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int largest = index;
        if (left < size &&
            heap[left].priority > heap[largest].priority) {
            largest = left;
        }
        if (right < size &&
            heap[right].priority > heap[largest].priority) {
            largest = right;
        }
        if (largest == index) {
            break;
        }
        Node temp = heap[index];
        heap[index] = heap[largest];
        heap[largest] = temp;

        index = largest;
    }
}

template <typename T, typename P>
void PriorityQueue<T, P>::build_heap() {
    for (int i = size / 2 - 1; i >= 0; i--) {
        sift_down(i);
    }
}

template <typename T, typename P>
PriorityQueue<T, P>::PriorityQueue() {
    capacity = 1;
    size = 0;
    heap = new Node[capacity];
}

template <typename T, typename P>
PriorityQueue<T, P>::~PriorityQueue() {
    delete[] heap;
}

template <typename T, typename P>
bool PriorityQueue<T, P>::is_empty() const {
    return size == 0;
}

template <typename T, typename P>
T PriorityQueue<T, P>::get_max() const {
    if (is_empty()) {
        throw out_of_range("PriorityQueue is empty");
    }
    return heap[0].value;
}

template <typename T, typename P>
void PriorityQueue<T, P>::insert(const T& value, const P& priority) {
    if (size == capacity) {
        resize();
    }
    heap[size] = Node(value, priority);
    sift_up(size);
    size++;
}

template <typename T, typename P>
T PriorityQueue<T, P>::extract_max() {
    if (is_empty()) {
        throw out_of_range("PriorityQueue is empty");
    }
    T result = heap[0].value;
    heap[0] = heap[size - 1];
    size--;
    if (size > 0) {
        sift_down(0);
    }
    return result;
}

template <typename T, typename P>
void PriorityQueue<T, P>::delete_max() {
    extract_max();
}

template <typename T, typename P>
void PriorityQueue<T, P>::merge(const PriorityQueue& another_queue) {
    if (this == &another_queue || another_queue.size == 0) {
        return;
    }
    int new_size = size + another_queue.size;
    int new_capacity = capacity;
    while (new_capacity < new_size) {
        new_capacity *= 2;
    }
    Node* new_heap = new Node[new_capacity];
    for (int i = 0; i < size; i++) {
        new_heap[i] = heap[i];
    }
    for (int i = 0; i < another_queue.size; i++) {
        new_heap[size + i] = another_queue.heap[i];
    }
    delete[] heap;
    heap = new_heap;
    size = new_size;
    capacity = new_capacity;
    build_heap();
}
template class PriorityQueue<int, int>; /* Вот тут у меня проблема. Судя по тому что я посмотрел
шаблонный класс должен принимать любые типы, но при этом при разнесении на модули типы нужно
указать явно, я указал <int, int>, но можно вообще любую пару использовать было */