#include "List.hpp"
#include "unit_test_framework.hpp"

using namespace std;

// Add your test cases here

TEST(test_stub) {
    // Add test code here
    ASSERT_TRUE(true);
}

TEST(test_list_empty) {
    List<int> list;
    ASSERT_EQUAL(list.size(), 0);
    ASSERT_TRUE(list.empty());
}

TEST(test_push_back) {
    List<int> list;
    list.push_back(1);
    ASSERT_EQUAL(list.front(), 1);
    ASSERT_EQUAL(list.back(), 1);
    ASSERT_EQUAL(list.size(), 1);
}

TEST(test_push_front) {
    List<int> list;
    list.push_front(1);
    list.push_front(2);
    ASSERT_EQUAL(list.front(), 2);
    ASSERT_EQUAL(list.back(), 1);
}

TEST(test_push_front_back) {
    List<int> list;
    list.push_back(1);
    list.push_front(3);
    list.push_front(2);
    ASSERT_EQUAL(list.front(), 2);
    ASSERT_EQUAL(list.back(), 1);
    ASSERT_EQUAL(list.size(), 3);
}

TEST(test_size_check) {
    List<int> list;

    list.push_back(15);
    list.push_front(19);
    list.push_back(34);
    list.pop_front();
    list.pop_back();
    list.push_back(27);

    ASSERT_EQUAL(list.size(), 2);
}

TEST(test_pop_front) {
    List<int> list;

    list.push_front(1);
    list.push_front(2);
    list.push_front(3);

    list.pop_front();

    ASSERT_EQUAL(list.size(), 2);
    ASSERT_EQUAL(list.front(), 2);
}

TEST(test_pop_back) {
    List<int> list;

    list.push_front(1);
    list.push_front(2);
    list.push_front(3);

    list.pop_back();

    ASSERT_EQUAL(list.size(), 2);
    ASSERT_EQUAL(list.back(), 2);
}

TEST(test_after_pop_empty) {
    List<int> list;

    list.push_front(34);

    list.pop_front();

    ASSERT_EQUAL(list.size(), 0);
    ASSERT_TRUE(list.empty());
}

TEST(test_pop_to_empty) {
    List<int> list;

    list.push_front(1);
    list.push_front(2);

    list.pop_front();
    list.pop_front();

    list.push_front(3);

    ASSERT_EQUAL(list.front(), 3);
    ASSERT_EQUAL(list.back(), 3);
}

TEST(test_clear) {
    List<int> list;

    list.push_front(1);
    list.push_front(2);
    list.push_front(3);

    list.clear();

    list.push_front(4);
    ASSERT_EQUAL(list.front(), 4);
    ASSERT_EQUAL(list.back(), 4);
}

// Iterator tests

TEST(test_begin_iterator_equals_end) {
    List<int> list;
    List<int>::Iterator it = list.begin();
    ASSERT_EQUAL(it, list.end());
}

TEST(test_backward_walk_after_push_back) {
    List<int> list;
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    List<int>::Iterator it = list.end();
    --it;
    ASSERT_EQUAL(*it, 3);
    --it;
    ASSERT_EQUAL(*it, 2);
    --it;
    ASSERT_EQUAL(*it, 1);
    ASSERT_TRUE(it == list.begin());
}

TEST(test_iterator_changes_value) {
    List<int> list;
    list.push_back(1);
    list.push_back(2);

    List<int>::Iterator it = list.begin();
    *it = 9;
    ASSERT_EQUAL(list.front(), 9);
    ++it;
    *it = 8;
    ASSERT_EQUAL(list.back(), 8);
}

TEST(test_postfix_increment) {
    List<int> list;
    list.push_back(1);
    list.push_back(2);

    List<int>::Iterator it = list.begin();
    List<int>::Iterator old = it++;
    ASSERT_EQUAL(*old, 1);
    ASSERT_EQUAL(*it, 2);
}

TEST(test_default_iterators) {
    List<int>::Iterator a;
    List<int>::Iterator b;
    ASSERT_TRUE(a == b);
    ASSERT_FALSE(a != b);

    List<int> list;
    ASSERT_TRUE(a != list.end());
    ASSERT_FALSE(a == list.end());
}

TEST(test_copy_is_independent) {
    List<int> original;
    original.push_back(1);
    original.push_back(2);
    original.push_back(3);

    List<int> copy(original);
    copy.push_back(4);
    copy.front() = 10;

    ASSERT_EQUAL(original.size(), 3);
    ASSERT_EQUAL(original.front(), 1);
    ASSERT_EQUAL(original.back(), 3);
    ASSERT_EQUAL(copy.size(), 4);
    ASSERT_EQUAL(copy.front(), 10);
    ASSERT_EQUAL(copy.back(), 4);
}

TEST(test_assign_overwrites) {
    List<int> a;
    a.push_back(1);
    a.push_back(2);

    List<int> b;
    b.push_back(7);
    b.push_back(8);
    b.push_back(9);

    a = b;
    ASSERT_EQUAL(a.size(), 3);
    ASSERT_EQUAL(a.front(), 7);
    ASSERT_EQUAL(a.back(), 9);

    b.pop_front();
    ASSERT_EQUAL(a.front(), 7);
    ASSERT_EQUAL(a.size(), 3);
}

TEST(test_self_assignment) {
    List<int> list;
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    List<int> &same = list;
    list = same;
    ASSERT_EQUAL(list.size(), 3);
    ASSERT_EQUAL(list.front(), 1);
    ASSERT_EQUAL(list.back(), 3);
}

TEST(test_insert_middle) {
    List<int> list;
    list.push_back(1);
    list.push_back(3);

    List<int>::Iterator spot = list.begin();
    ++spot;
    List<int>::Iterator it = list.insert(spot, 2);
    ASSERT_EQUAL(*it, 2);
    ASSERT_EQUAL(list.size(), 3);

    it = list.begin();
    ASSERT_EQUAL(*it, 1);
    ++it;
    ASSERT_EQUAL(*it, 2);
    ++it;
    ASSERT_EQUAL(*it, 3);

    it = list.end();
    --it;
    ASSERT_EQUAL(*it, 3);
    --it;
    ASSERT_EQUAL(*it, 2);
    --it;
    ASSERT_EQUAL(*it, 1);
}

TEST(test_insert_into_empty) {
    List<int> list;
    List<int>::Iterator it = list.insert(list.end(), 5);
    ASSERT_EQUAL(*it, 5);
    ASSERT_EQUAL(list.size(), 1);
    ASSERT_EQUAL(list.front(), 5);
    ASSERT_EQUAL(list.back(), 5);
}

TEST(test_erase_middle) {
    List<int> list;
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    List<int>::Iterator spot = list.begin();
    ++spot;
    List<int>::Iterator it = list.erase(spot);
    ASSERT_EQUAL(*it, 3);
    ASSERT_EQUAL(list.size(), 2);

    it = list.begin();
    ASSERT_EQUAL(*it, 1);
    ++it;
    ASSERT_EQUAL(*it, 3);

    it = list.end();
    --it;
    ASSERT_EQUAL(*it, 3);
    --it;
    ASSERT_EQUAL(*it, 1);
}

TEST(test_erase_last) {
    List<int> list;
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    List<int>::Iterator spot = list.end();
    --spot;
    List<int>::Iterator it = list.erase(spot);
    ASSERT_TRUE(it == list.end());
    ASSERT_EQUAL(list.back(), 2);
    ASSERT_EQUAL(list.size(), 2);

    it = list.end();
    --it;
    ASSERT_EQUAL(*it, 2);
}

TEST(test_erase_only_item) {
    List<int> list;
    list.push_back(4);

    List<int>::Iterator it = list.erase(list.begin());
    ASSERT_TRUE(it == list.end());
    ASSERT_TRUE(list.empty());
    ASSERT_EQUAL(list.size(), 0);

    list.push_back(6);
    ASSERT_EQUAL(list.front(), 6);
    ASSERT_EQUAL(list.back(), 6);
}



TEST_MAIN()
