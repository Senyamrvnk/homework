#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "BST.h"

TEST_CASE("BST construction") {
    BST tree;
    CHECK(tree.size() == 0);
    CHECK(tree.unique_size() == 0);
    CHECK_FALSE(tree.contains(10));
}
TEST_CASE("Insert elements") {
    BST tree;
    tree.insert(10);
    tree.insert(5);
    tree.insert(15);
    CHECK(tree.size() == 3);
    CHECK(tree.unique_size() == 3);
    CHECK(tree.contains(10));
    CHECK(tree.contains(5));
    CHECK(tree.contains(15));
}
TEST_CASE("Insert duplicate elements") {
    BST tree;
    tree.insert(10);
    tree.insert(10);
    tree.insert(10);
    CHECK(tree.size() == 3);
    CHECK(tree.unique_size() == 1);
    CHECK(tree.contains(10));
}
TEST_CASE("Contains") {
    BST tree;
    tree.insert(10);
    tree.insert(5);
    tree.insert(15);
    CHECK(tree.contains(10));
    CHECK(tree.contains(5));
    CHECK(tree.contains(15));
    CHECK_FALSE(tree.contains(20));
}
TEST_CASE("Erase element") {
    BST tree;
    tree.insert(10);
    tree.insert(5);
    tree.insert(15);
    tree.erase(5);
    CHECK_FALSE(tree.contains(5));
    CHECK(tree.contains(10));
    CHECK(tree.contains(15));
    CHECK(tree.size() == 2);
    CHECK(tree.unique_size() == 2);
}
TEST_CASE("Erase nonexistent element") {
    BST tree;
    tree.insert(10);
    tree.insert(5);
    tree.erase(20);
    CHECK(tree.size() == 2);
    CHECK(tree.unique_size() == 2);
    CHECK(tree.contains(10));
    CHECK(tree.contains(5));
}
TEST_CASE("Erase duplicate element") {
    BST tree;
    tree.insert(10);
    tree.insert(10);
    tree.insert(10);
    tree.erase(10);
    CHECK(tree.size() == 2);
    CHECK(tree.unique_size() == 1);
    CHECK(tree.contains(10));
    tree.erase(10);
    CHECK(tree.size() == 1);
    CHECK(tree.unique_size() == 1);
    tree.erase(10);
    CHECK(tree.size() == 0);
    CHECK(tree.unique_size() == 0);
    CHECK_FALSE(tree.contains(10));
}
TEST_CASE("Erase leaf node") {
    BST tree;
    tree.insert(10);
    tree.insert(5);
    tree.insert(15);
    tree.erase(5);
    CHECK_FALSE(tree.contains(5));
    CHECK(tree.size() == 2);
    CHECK(tree.unique_size() == 2);
}
TEST_CASE("Erase node with one child") {
    BST tree;
    tree.insert(10);
    tree.insert(5);
    tree.insert(3);
    tree.erase(5);
    CHECK(tree.contains(10));
    CHECK(tree.contains(3));
    CHECK_FALSE(tree.contains(5));
    CHECK(tree.size() == 2);
    CHECK(tree.unique_size() == 2);
}
TEST_CASE("Erase node with two children") {
    BST tree;
    tree.insert(10);
    tree.insert(5);
    tree.insert(15);
    tree.insert(12);
    tree.insert(20);
    tree.erase(10);
    CHECK_FALSE(tree.contains(10));
    CHECK(tree.contains(5));
    CHECK(tree.contains(12));
    CHECK(tree.contains(15));
    CHECK(tree.contains(20));
    CHECK(tree.size() == 4);
    CHECK(tree.unique_size() == 4);
}
TEST_CASE("Erase root node") {
    BST tree;
    tree.insert(10);
    tree.insert(5);
    tree.insert(15);
    tree.erase(10);
    CHECK_FALSE(tree.contains(10));
    CHECK(tree.contains(5));
    CHECK(tree.contains(15));
    CHECK(tree.size() == 2);
    CHECK(tree.unique_size() == 2);
}
TEST_CASE("Erase node with successor containing duplicates") {
    BST tree;
    tree.insert(10);
    tree.insert(5);
    tree.insert
}