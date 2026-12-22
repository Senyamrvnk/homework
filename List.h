#pragma once

class Node {
public:
    int data;
    Node* next;
    Node* prev;
};

class List {
private:
    Node* head;
    Node* tail;

public:
    List();
    void push_back(int value);// Добавление элемента в конец списка
    void push_front(int value);// Добавление элемента в начало списка
    void pop_front(); // Удаление первого элемента
    void pop_back();// Удаление последнего элемента
    bool contains(int value);// Проверка наличия элемента
    void print();// Вывод списка
    void print_reverse();// Вывод списка в обратном порядке
    bool empty();// Проверка на пустоту
    int size();// Получение количества элементов
    ~List();// Деструктор списка
};
