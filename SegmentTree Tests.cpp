#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "SegmentTree.h"

TEST_CASE("Segment tree creation") {
    vector<int> a = {0, 5, 2, 8, 1};
    SegmentTree tree(a, 4);
    CHECK((tree.query(1, 4) == make_pair(8, 3)));
}

TEST_CASE("Query on the entire range") {
    vector<int> a = {0, 5, 2, 8, 1};
    SegmentTree tree(a, 4);
    CHECK((tree.query(1, 4) == make_pair(8, 3)));
}

TEST_CASE("Query on a single element") {
    vector<int> a = {0, 5, 2, 8, 1};
    SegmentTree tree(a, 4);
    CHECK((tree.query(2, 2) == make_pair(2, 2)));
}

TEST_CASE("Query on a subrange") {
    vector<int> a = {0, 5, 2, 8, 1, 7};
    SegmentTree tree(a, 5);
    CHECK((tree.query(2, 5) == make_pair(8, 3)));
}

TEST_CASE("Maximum at the left boundary") {
    vector<int> a = {0, 10, 5, 3, 1};
    SegmentTree tree(a, 4);
    CHECK((tree.query(1, 3) == make_pair(10, 1)));
}

TEST_CASE("Maximum at the right boundary") {
    vector<int> a = {0, 1, 3, 5, 10};
    SegmentTree tree(a, 4);
    CHECK((tree.query(1, 4) == make_pair(10, 4)));
}

TEST_CASE("Query with equal maximum values") {
    vector<int> a = {0, 5, 9, 9, 2};
    SegmentTree tree(a, 4);
    CHECK((tree.query(1, 4) == make_pair(9, 2)));
}

TEST_CASE("Updating an element") {
    vector<int> a = {0, 5, 2, 8, 1};
    SegmentTree tree(a, 4);
    tree.update(2, 12);
    CHECK((tree.query(1, 4) == make_pair(12, 2)));
}

TEST_CASE("Updating the current maximum") {
    vector<int> a = {0, 5, 2, 8, 1};
    SegmentTree tree(a, 4);
    tree.update(3, 0);
    CHECK((tree.query(1, 4) == make_pair(5, 1)));
}

TEST_CASE("Updating an element with a negative value") {
    vector<int> a = {0, 5, 2, 8, 1};
    SegmentTree tree(a, 4);
    tree.update(3, -10);
    CHECK((tree.query(1, 4) == make_pair(5, 1)));
}

TEST_CASE("Query after multiple updates") {
    vector<int> a = {0, 5, 2, 8, 1};
    SegmentTree tree(a, 4);
    tree.update(1, 20);
    tree.update(4, 25);
    CHECK((tree.query(1, 4) == make_pair(25, 4)));
    CHECK((tree.query(1, 3) == make_pair(20, 1)));
}

TEST_CASE("Invalid query with left boundary below one") {
    vector<int> a = {0, 5, 2, 8, 1};
    SegmentTree tree(a, 4);
    CHECK_THROWS(tree.query(0, 2));
}

TEST_CASE("Invalid query with right boundary above array size") {
    vector<int> a = {0, 5, 2, 8, 1};
    SegmentTree tree(a, 4);
    CHECK_THROWS(tree.query(1, 5));
}

TEST_CASE("Invalid query with left boundary greater than right boundary") {
    vector<int> a = {0, 5, 2, 8, 1};
    SegmentTree tree(a, 4);
    CHECK_THROWS(tree.query(3, 2));
}

TEST_CASE("Updating an invalid position") {
    vector<int> a = {0, 5, 2, 8, 1};
    SegmentTree tree(a, 4);
    CHECK_THROWS(tree.update(0, 10));
    CHECK_THROWS(tree.update(5, 10));
}

TEST_CASE("Creating a tree with zero elements") {
    vector<int> a = {0};
    CHECK_THROWS(SegmentTree(a, 0));
}

TEST_CASE("Creating a tree with an invalid array size") {
    vector<int> a = {0, 5, 2};
    CHECK_THROWS(SegmentTree(a, 3));
}