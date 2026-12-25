#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Stack.h"

TEST_CASE("Stack construction") {
    Stack s;
    CHECK(isEmpty(&s));
    CHECK(size(&s) == 0);
}

TEST_CASE("Push elements") {
    Stack s;
    push(&s, 10);
    push(&s, 20);
    push(&s, 30);
    CHECK_FALSE(isEmpty(&s));
    CHECK(size(&s) == 3);
    CHECK(top(&s) == 30);
}

TEST_CASE("Push and pop") {
    Stack s;
    push(&s, 10);
    push(&s, 20);
    push(&s, 30);
    pop(&s);
    CHECK(size(&s) == 2);
    CHECK(top(&s) == 20);
    pop(&s);
    CHECK(size(&s) == 1);
    CHECK(top(&s) == 10);
}

TEST_CASE("Pop last element") {
    Stack s;
    push(&s, 10);
    pop(&s);
    CHECK(isEmpty(&s));
    CHECK(size(&s) == 0);
}

TEST_CASE("Pop from empty stack") {
    Stack s;
    CHECK_THROWS(pop(&s));
    CHECK(isEmpty(&s));
    CHECK(size(&s) == 0);
}

TEST_CASE("Top") {
    Stack s;
    push(&s, 10);
    CHECK(top(&s) == 10);
    push(&s, 20);
    CHECK(top(&s) == 20);
    push(&s, 30);
    CHECK(top(&s) == 30);
}

TEST_CASE("Top of empty stack") {
    Stack s;
    CHECK_THROWS(top(&s));
    CHECK(isEmpty(&s));
}

TEST_CASE("Clear stack") {
    Stack s;
    push(&s, 10);
    push(&s, 20);
    push(&s, 30);
    clear(&s);
    CHECK(isEmpty(&s));
    CHECK(size(&s) == 0);
}

TEST_CASE("Clear empty stack") {
    Stack s;
    clear(&s);
    CHECK(isEmpty(&s));
    CHECK(size(&s) == 0);
}

TEST_CASE("Negative values and zero") {
    Stack s;
    push(&s, -10);
    push(&s, 0);
    push(&s, 10);
    CHECK(size(&s) == 3);
    CHECK(top(&s) == 10);
    pop(&s);
    CHECK(top(&s) == 0);
    pop(&s);
    CHECK(top(&s) == -10);
}

TEST_CASE("Null stack") {
    CHECK_THROWS(isEmpty(nullptr));
    CHECK_THROWS(push(nullptr, 10));
    CHECK_THROWS(pop(nullptr));
    CHECK_THROWS(size(nullptr));
    CHECK_THROWS(top(nullptr));
    CHECK_THROWS(clear(nullptr));
}