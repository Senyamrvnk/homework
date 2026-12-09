#pragma once

struct Node {
    int value;
    Node* next;
};

struct Stack {
    Node* top = nullptr;
    int size = 0;
};

bool isEmpty(const Stack* s); // проверка на пустоту
void push(Stack* s, int value); // добавление
void pop(Stack* s); // удаление
int size(const Stack* s); // длина
int top(const Stack* s); // получение верхнего элемента
void clear(Stack* s); // очистка