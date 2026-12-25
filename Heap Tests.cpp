#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Heap.h"

TEST_CASE("Heap creation") {
    vector<int> pos(5, -1);
    Heap heap(pos);
    CHECK(heap.size() == 0);
}

TEST_CASE("Adding elements") {
    vector<int> pos(5, -1);
    Heap heap(pos);
    heap.push(10, 0);
    heap.push(20, 1);
    heap.push(15, 2);
    CHECK(heap.size() == 3);
    CHECK(heap.top() == 1);
}

TEST_CASE("Adding one element") {
    vector<int> pos(3, -1);
    Heap heap(pos);
    heap.push(10, 0);
    CHECK(heap.size() == 1);
    CHECK(heap.top() == 0);
}

TEST_CASE("Sift up after insertion") {
    vector<int> pos(5, -1);
    Heap heap(pos);
    heap.push(10, 0);
    heap.push(20, 1);
    CHECK(heap.top() == 1);
    CHECK(pos[1] == 0);
    CHECK(pos[0] == 1);
}

TEST_CASE("Getting the top element") {
    vector<int> pos(5, -1);
    Heap heap(pos);
    heap.push(30, 0);
    heap.push(20, 1);
    heap.push(10, 2);
    CHECK(heap.top() == 0);
}

TEST_CASE("Removing the top element") {
    vector<int> pos(5, -1);
    Heap heap(pos);
    heap.push(30, 0);
    heap.push(20, 1);
    heap.push(10, 2);
    heap.pop();
    CHECK(heap.size() == 2);
    CHECK(heap.top() == 1);
    CHECK(pos[0] == -1);
}

TEST_CASE("Sift down after removal") {
    vector<int> pos(5, -1);
    Heap heap(pos);
    heap.push(50, 0);
    heap.push(30, 1);
    heap.push(40, 2);
    heap.push(10, 3);
    heap.pop();
    CHECK(heap.top() == 2);
    CHECK(heap.size() == 3);
}

TEST_CASE("Removing all elements") {
    vector<int> pos(3, -1);
    Heap heap(pos);
    heap.push(30, 0);
    heap.push(20, 1);
    heap.push(10, 2);
    heap.pop();
    heap.pop();
    heap.pop();
    CHECK(heap.size() == 0);
    CHECK(pos[0] == -1);
    CHECK(pos[1] == -1);
    CHECK(pos[2] == -1);
}

TEST_CASE("Updating an element's priority") {
    vector<int> pos(4, -1);
    Heap heap(pos);
    heap.push(10, 0);
    heap.push(20, 1);
    heap.push(15, 2);
    heap.update(0, 30);
    CHECK(heap.top() == 0);
    CHECK(heap.size() == 3);
}

TEST_CASE("Checking element positions") {
    vector<int> pos(4, -1);
    Heap heap(pos);
    heap.push(10, 0);
    heap.push(30, 1);
    heap.push(20, 2);
    CHECK(pos[1] == 0);
    CHECK(pos[0] != -1);
    CHECK(pos[2] != -1);
}

TEST_CASE("Getting an element from an empty heap") {
    vector<int> pos(3, -1);
    Heap heap(pos);
    CHECK_THROWS(heap.top());
}

TEST_CASE("Removing an element from an empty heap") {
    vector<int> pos(3, -1);
    Heap heap(pos);
    CHECK_THROWS(heap.pop());
}