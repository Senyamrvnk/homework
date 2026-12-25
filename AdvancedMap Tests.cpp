#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "AdvancedMap.h"
#include <bits/stdc++.h>
using namespace std;

TEST_CASE("AdvancedMap creation") {
    AdvancedMap<string, int> map;
    CHECK(map.size() == 0);
}

TEST_CASE("Insert and get an element") {
    AdvancedMap<string, int> map;
    map.insert("apple", 10);
    CHECK(map.get("apple") == 10);
}

TEST_CASE("Insert multiple elements") {
    AdvancedMap<string, int> map;
    map.insert("apple", 10);
    map.insert("banana", 20);
    map.insert("orange", 30);
    CHECK(map.get("apple") == 10);
    CHECK(map.get("banana") == 20);
    CHECK(map.get("orange") == 30);
    CHECK(map.size() == 3);
}

TEST_CASE("Insert an element with an existing key") {
    AdvancedMap<string, int> map;
    map.insert("apple", 10);
    CHECK_THROWS(map.insert("apple", 20));
}

TEST_CASE("Get a non-existing key") {
    AdvancedMap<string, int> map;
    CHECK_THROWS(map.get("apple"));
}

TEST_CASE("Check whether a key exists") {
    AdvancedMap<string, int> map;
    map.insert("apple", 10);
    CHECK(map.contains("apple") == true);
    CHECK(map.contains("banana") == false);
}

TEST_CASE("Update an existing element") {
    AdvancedMap<string, int> map;
    map.insert("apple", 10);
    map.update("apple", 50);
    CHECK(map.get("apple") == 50);
}

TEST_CASE("Update a non-existing element") {
    AdvancedMap<string, int> map;
    CHECK_THROWS(map.update("apple", 50));
}

TEST_CASE("Remove an existing element") {
    AdvancedMap<string, int> map;
    map.insert("apple", 10);
    map.remove("apple");
    CHECK(map.contains("apple") == false);
    CHECK(map.size() == 0);
}

TEST_CASE("Remove a non-existing element") {
    AdvancedMap<string, int> map;
    CHECK_THROWS(map.remove("apple"));
}

TEST_CASE("Remove one element from multiple elements") {
    AdvancedMap<string, int> map;
    map.insert("apple", 10);
    map.insert("banana", 20);
    map.insert("orange", 30);
    map.remove("banana");
    CHECK(map.contains("apple") == true);
    CHECK(map.contains("banana") == false);
    CHECK(map.contains("orange") == true);
    CHECK(map.size() == 2);
}

TEST_CASE("Clear the map") {
    AdvancedMap<string, int> map;
    map.insert("apple", 10);
    map.insert("banana", 20);
    map.clear();
    CHECK(map.size() == 0);
    CHECK(map.contains("apple") == false);
    CHECK(map.contains("banana") == false);
}

TEST_CASE("Clear an empty map") {
    AdvancedMap<string, int> map;
    map.clear();
    CHECK(map.size() == 0);
}

TEST_CASE("Rehash the map") {
    AdvancedMap<string, int> map;
    for (int i = 0; i < 20; i++) {
        map.insert("key" + to_string(i), i);
    }
    CHECK(map.size() == 20);
    for (int i = 0; i < 20; i++) {
        CHECK(map.get("key" + to_string(i)) == i);
    }
}

TEST_CASE("Handle multiple keys in the same bucket") {
    AdvancedMap<string, int> map;
    vector<string> keys;
    size_t targetBucket = 0;
    for (int i = 0; keys.size() < 9; i++) {
        string key = "key" + to_string(i);
        size_t bucket = hash<string>{}(key) % 8;
        if (keys.empty()) {
            targetBucket = bucket;
        }
        if (bucket == targetBucket) {
            keys.push_back(key);
        }
    }
    for (int i = 0; i < 9; i++) {
        map.insert(keys[i], i);
    }
    CHECK(map.size() == 9);
    for (int i = 0; i < 9; i++) {
        CHECK(map.get(keys[i]) == i);
    }
}

TEST_CASE("Remove all elements one by one") {
    AdvancedMap<string, int> map;
    map.insert("apple", 10);
    map.insert("banana", 20);
    map.insert("orange", 30);
    map.remove("apple");
    map.remove("banana");
    map.remove("orange");
    CHECK(map.size() == 0);
}