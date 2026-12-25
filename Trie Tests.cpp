#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Trie.h"

TEST_CASE("Trie creation") {
    Trie trie;
    CHECK(trie.search("apple") == false);
}

TEST_CASE("Insert and search a word") {
    Trie trie;
    trie.insert("apple");
    CHECK(trie.search("apple") == true);
}

TEST_CASE("Search a word that was not inserted") {
    Trie trie;
    trie.insert("apple");
    CHECK(trie.search("banana") == false);
}

TEST_CASE("Search a prefix as a complete word") {
    Trie trie;
    trie.insert("apple");
    CHECK(trie.search("app") == false);
}

TEST_CASE("Search a word with a shared prefix") {
    Trie trie;
    trie.insert("apple");
    trie.insert("application");
    CHECK(trie.search("apple") == true);
    CHECK(trie.search("application") == true);
}

TEST_CASE("Insert multiple words") {
    Trie trie;
    trie.insert("cat");
    trie.insert("car");
    trie.insert("dog");
    CHECK(trie.search("cat") == true);
    CHECK(trie.search("car") == true);
    CHECK(trie.search("dog") == true);
}

TEST_CASE("Insert the same word twice") {
    Trie trie;
    trie.insert("hello");
    trie.insert("hello");
    CHECK(trie.search("hello") == true);
}

TEST_CASE("Check an existing prefix") {
    Trie trie;
    trie.insert("application");
    CHECK(trie.startsWith("app") == true);
}

TEST_CASE("Check a complete word as a prefix") {
    Trie trie;
    trie.insert("apple");
    CHECK(trie.startsWith("apple") == true);
}

TEST_CASE("Check a non-existing prefix") {
    Trie trie;
    trie.insert("apple");
    CHECK(trie.startsWith("ban") == false);
}

TEST_CASE("Check an empty prefix") {
    Trie trie;
    CHECK(trie.startsWith("") == true);
}

TEST_CASE("Search an empty word") {
    Trie trie;
    CHECK(trie.search("") == false);
}

TEST_CASE("Insert and search a single-character word") {
    Trie trie;
    trie.insert("a");
    CHECK(trie.search("a") == true);
}

TEST_CASE("Insert a word with an invalid character") {
    Trie trie;
    CHECK_THROWS(trie.insert("Hello"));
}

TEST_CASE("Search a word with an invalid character") {
    Trie trie;
    CHECK_THROWS(trie.search("hello1"));
}