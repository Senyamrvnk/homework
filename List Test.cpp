#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "List.h"

TEST_CASE("List construction") {
    List list;
    CHECK(list.empty());
    CHECK(list.size() == 0);
}

TEST_CASE("Push back") {
    List list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);
    CHECK_FALSE(list.empty());
    CHECK(list.size() == 3);
    CHECK(list.contains(10));
    CHECK(list.contains(20));
    CHECK(list.contains(30));
}

TEST_CASE("Push front") {
    List list;
    list.push_front(10);
    list.push_front(20);
    list.push_front(30);
    CHECK(list.size() == 3);
    CHECK(list.contains(10));
    CHECK(list.contains(20));
    CHECK(list.contains(30));
}

TEST_CASE("Push front and back") {
    List list;
    list.push_back(20);
    list.push_front(10);
    list.push_back(30);
    list.push_front(0);
    CHECK(list.size() == 4);
    CHECK(list.contains(0));
    CHECK(list.contains(10));
    CHECK(list.contains(20));
    CHECK(list.contains(30));
}

TEST_CASE("Pop front") {
    List list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);
    list.pop_front();
    CHECK(list.size() == 2);
    CHECK_FALSE(list.contains(10));
    CHECK(list.contains(20));
    CHECK(list.contains(30));
}

TEST_CASE("Pop back") {
    List list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);
    list.pop_back();
    CHECK(list.size() == 2);
    CHECK(list.contains(10));
    CHECK(list.contains(20));
    CHECK_FALSE(list.contains(30));
}

TEST_CASE("Remove last element") {
    List list;
    list.push_back(10);
    list.pop_back();
    CHECK(list.empty());
    CHECK(list.size() == 0);
    list.push_front(20);
    list.pop_front();
    CHECK(list.empty());
    CHECK(list.size() == 0);
}

TEST_CASE("Pop from empty list") {
    List list;
    CHECK_THROWS(list.pop_front());
    CHECK_THROWS(list.pop_back());
    CHECK(list.empty());
    CHECK(list.size() == 0);
}

TEST_CASE("Contains") {
    List list;
    list.push_back(10);
    list.push_back(20);
    CHECK(list.contains(10));
    CHECK(list.contains(20));
    CHECK_FALSE(list.contains(30));
    CHECK_FALSE(list.contains(-1));
}

TEST_CASE("Duplicate elements") {
    List list;
    list.push_back(10);
    list.push_back(10);
    list.push_front(10);
    CHECK(list.size() == 3);
    CHECK(list.contains(10));
    list.pop_front();
    CHECK(list.size() == 2);
    CHECK(list.contains(10));
}

TEST_CASE("Negative values and zero") {
    List list;
    list.push_back(-10);
    list.push_back(0);
    list.push_back(10);
    CHECK(list.size() == 3);
    CHECK(list.contains(-10));
    CHECK(list.contains(0));
    CHECK(list.contains(10));
}

TEST_CASE("Clear list by removing elements") {
    List list;
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);
    list.pop_front();
    list.pop_front();
    list.pop_front();
    CHECK(list.empty());
    CHECK(list.size() == 0);
    list.push_back(4);
    CHECK(list.size() == 1);
    CHECK(list.contains(4));
}