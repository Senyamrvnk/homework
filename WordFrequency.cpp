#include "AdvancedMap.h"
#include <bits/stdc++.h>
using namespace std;

int main() {
    AdvancedMap<string, int> frequency;
    vector<string> uniqueWords;
    string word;
    while (cin >> word) {
        if (frequency.contains(word)) {
            frequency.update(word, frequency.get(word) + 1);
        } else {
            frequency.insert(word, 1);
            uniqueWords.push_back(word);
        }
    }
    for (const string& currentWord : uniqueWords) {
        cout << currentWord << " " << frequency.get(currentWord) << endl;
    }
}