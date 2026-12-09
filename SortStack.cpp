#include "Stack.h"
#include <bits/stdc++.h>
using namespace std;

void sortStack(Stack* s) {
    Stack temp;
    while (!isEmpty(s)) {
        int x = top(s);
        pop(s);
        while (!isEmpty(&temp) && top(&temp) > x) {
            push(s, top(&temp));
            pop(&temp);
        }
        push(&temp, x);
    }
    while (!isEmpty(&temp)) {
        push(s, top(&temp));
        pop(&temp);
    }
}