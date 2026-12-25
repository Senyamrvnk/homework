#pragma once
#include <vector>
using namespace std;

class Heap {
public:
    vector<pair<int, int>> arr;
    vector<int>& pos;
    Heap(vector<int>& p); // конструктор
    void sift_up(int i); // просеивание вверх
    void sift_down(int i); // просеивание вниз
    void push(int next, int car); // добавление
    void update(int car, int next); // обновление
    int top(); // получение верхнего элемента
    void pop(); // удаление верхнего элемента
    int size(); // размер кучи
};