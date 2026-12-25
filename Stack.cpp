#include "Stack.h"
#include <iostream>
using namespace std;

bool isEmpty(const Stack* s) {
    if (s == nullptr) {
        throw "Stack is null";
    }
    return s->top == nullptr;
}

void push(Stack* s, double value) {
    if (s == nullptr) {
        throw "Stack is null";
    }
    Node* newNode = new Node{value, s->top};
    s->top = newNode;
    s->size++;
}

void pop(Stack* s) {
    if (s == nullptr) {
        throw "Stack is null";
    }
    if (isEmpty(s)) {
        throw "Stack is empty";
    }

    Node* temp = s->top;
    s->top = s->top->next;
    delete temp;
    s->size--;
}

int size(const Stack* s) {
    if (s == nullptr) {
        throw "Stack is null";
    }
    return s->size;
}

double top(const Stack* s) {
    if (s == nullptr) {
        throw "Stack is null";
    }
    if (isEmpty(s)) {
        throw "Stack is empty";
    }
    return s->top->value;
}

void clear(Stack* s) {
    if (s == nullptr) {
        throw "Stack is null";
    }
    while (!isEmpty(s)) {
        pop(s);
    }
}