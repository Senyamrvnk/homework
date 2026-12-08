#include "Stack.h"
#include <iostream>
using namespace std;

bool isEmpty(const Stack* s) {
    return s->top == nullptr;
}

void push(Stack* s, double value) {
    Node* newNode = new Node{value, s->top};
    s->top = newNode;
    s->size++;
}

void pop(Stack* s) {
    if (isEmpty(s)) {
        throw "Stack is empty";
    }

    Node* temp = s->top;
    s->top = s->top->next;
    delete temp;
    s->size--;
}

int size(const Stack* s) {
    return s->size;
}

double top(const Stack* s) {
    if (isEmpty(s)) {
        throw "Stack is empty";
    }
    return s->top->value;
}

void clear(Stack* s) {
    while (!isEmpty(s)) {
        pop(s);
    }
}