#include "Heap.h"
#include <bits/stdc++.h>
using namespace std;

int lastStoneWeight(int n) {
    vector<int> pos(2 * n, -1);
    Heap h(pos);
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        h.push(x, i);
    }
    int id = n;
    while (h.size() > 1) {
        int y = h.top();
        h.pop();
        int x = h.top();
        h.pop();
        if (x != y) {
            h.push(y - x, id);
            id++;
        }
    }
    if (h.size() == 0) {
        return 0;
    }
    return h.top();
}