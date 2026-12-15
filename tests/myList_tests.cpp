
#include <gtest/gtest.h>

#include "myList.h"

#include <string>
#include <vector>
#include <utility>


//вспомогательная функция

template <typename T>
std::vector<T> ToVector(myList<T>& list)
{
    std::vector<T> result;

    for (auto it = list.begin(); it != list.end(); ++it)
    {
        result.push_back(*it);
    }

    return result;
}


TEST(MyListTests, DefaultConstructorCreatesEmptyList)
{
    myList<int> list;

    EXPECT_TRUE(list.empty());
    EXPECT_TRUE(list.begin() == list.end());
}


TEST(MyListTests, PushFrontAndPushBack)
{
    myList<int> list;

    list.push_back(10);
    list.push_back(20);
    list.push_front(5);

    EXPECT_EQ(ToVector(list), (std::vector<int>{5, 10, 20}));
}


TEST(MyListTests, PopFrontRemovesFirstElement)
{
    myList<int> list;

    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    list.pop_front();

    EXPECT_EQ(ToVector(list), (std::vector<int>{20, 30}));
}


TEST(MyListTests, PopFrontOnEmptyListThrows)
{
    myList<int> list;

    EXPECT_THROW(list.pop_front(), std::out_of_range);
}


TEST(MyListTests, ClearRemovesAllElements)
{
    myList<int> list;

    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    list.clear();

    EXPECT_TRUE(list.empty());
    EXPECT_TRUE(list.begin() == list.end());
}



TEST(MyListTests, IteratorTraversesAllElements)
{
    myList<int> list;

    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    EXPECT_EQ(ToVector(list), (std::vector<int>{10, 20, 30}));
}


TEST(MyListTests, PrefixIncrementMovesToNextElement)
{
    myList<int> list;

    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    auto it = list.begin();

    it++;

    EXPECT_EQ(*it, 20);
}


TEST(MyListTests, PostfixIncrementReturnsPreviousPosition)
{
    myList<int> list;

    list.push_back(10);
    list.push_back(20);

    auto it = list.begin();

    auto previous = it++;

    EXPECT_EQ(*previous, 10);
    EXPECT_EQ(*it, 20);
}


TEST(MyListTests, EraseAfterRemovesNextElement)
{
    myList<int> list;

    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    auto prev = list.begin();

    auto next = list.erase_after(prev);

    EXPECT_EQ(*next, 30);
    EXPECT_EQ(ToVector(list), (std::vector<int>{10, 30}));
}


TEST(MyListTests, EraseAfterLastElementThrows)
{
    myList<int> list;

    list.push_back(10);
    list.push_back(20);

    auto last = list.begin();
    ++last;

    EXPECT_THROW(list.erase_after(last), std::out_of_range);
}



TEST(MyListTests, CopyConstructorCreatesIndependentCopy)
{
    myList<int> original;

    original.push_back(10);
    original.push_back(20);
    original.push_back(30);

    myList<int> copy(original);

    original.push_back(40);

    EXPECT_EQ(ToVector(original), (std::vector<int>{10, 20, 30, 40}));

    EXPECT_EQ(ToVector(copy), (std::vector<int>{10, 20, 30}));
}


TEST(MyListTests, CopyAssignmentCopiesElements)
{
    myList<int> source;
    myList<int> destination;

    source.push_back(10);
    source.push_back(20);

    destination.push_back(99);

    destination = source;

    EXPECT_EQ(ToVector(destination), (std::vector<int>{10, 20}));
}


TEST(MyListTests, SelfCopyAssignmentDoesNotChangeList)
{
    myList<int> list;

    list.push_back(10);
    list.push_back(20);

    list = list;

    EXPECT_EQ(ToVector(list), (std::vector<int>{10, 20}));
}



TEST(MyListTests, MoveConstructorTransfersElements)
{
    myList<int> source;

    source.push_back(10);
    source.push_back(20);
    source.push_back(30);

    myList<int> destination(std::move(source));

    EXPECT_TRUE(source.empty());

    EXPECT_EQ(ToVector(destination), (std::vector<int>{10, 20, 30}));
}


TEST(MyListTests, MovedFromListCanBeUsedAgain)
{
    myList<int> source;

    source.push_back(10);

    myList<int> destination(std::move(source));

    source.push_back(777);

    EXPECT_EQ(ToVector(source), (std::vector<int>{777}));
}


TEST(MyListTests, MoveAssignmentTransfersElements)
{
    myList<int> source;
    myList<int> destination;

    source.push_back(10);
    source.push_back(20);

    destination.push_back(99);
    destination.push_back(100);

    destination = std::move(source);

    EXPECT_TRUE(source.empty());

    EXPECT_EQ(ToVector(destination), (std::vector<int>{10, 20}));
}


TEST(MyListTests, SelfMoveAssignmentDoesNotChangeList)
{
    myList<int> list;

    list.push_back(10);
    list.push_back(20);

    list = std::move(list);

    EXPECT_EQ(ToVector(list), (std::vector<int>{10, 20}));
}



TEST(RemoveDuplicatesTests, EmptyList)
{
    myList<int> list;

    list.removeDuplicates();

    EXPECT_TRUE(list.empty());
}


TEST(RemoveDuplicatesTests, SingleElement)
{
    myList<int> list;

    list.push_back(5);

    list.removeDuplicates();

    EXPECT_EQ(ToVector(list), (std::vector<int>{5}));
}


TEST(RemoveDuplicatesTests, NoDuplicates)
{
    myList<int> list;

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);
    list.push_back(4);

    list.removeDuplicates();

    EXPECT_EQ(ToVector(list), (std::vector<int>{1, 2, 3, 4}));
}


TEST(RemoveDuplicatesTests, ExampleFromAssignment)
{
    myList<int> list;

    list.push_back(1);
    list.push_back(3);
    list.push_back(3);
    list.push_back(2);
    list.push_back(3);
    list.push_back(1);
    list.push_back(4);

    list.removeDuplicates();

    EXPECT_EQ(ToVector(list), (std::vector<int>{1, 3, 2, 4}));
}


TEST(RemoveDuplicatesTests, ConsecutiveDuplicates)
{
    myList<int> list;

    list.push_back(1);
    list.push_back(3);
    list.push_back(3);
    list.push_back(3);
    list.push_back(2);

    list.removeDuplicates();

    EXPECT_EQ(ToVector(list), (std::vector<int>{1, 3, 2}));
}


TEST(RemoveDuplicatesTests, DuplicatesAtBeginning)
{
    myList<int> list;

    list.push_back(5);
    list.push_back(5);
    list.push_back(5);
    list.push_back(10);

    list.removeDuplicates();

    EXPECT_EQ(ToVector(list), (std::vector<int>{5, 10}));
}


TEST(RemoveDuplicatesTests, AllElementsAreDuplicates)
{
    myList<int> list;

    list.push_back(7);
    list.push_back(7);
    list.push_back(7);
    list.push_back(7);

    list.removeDuplicates();

    EXPECT_EQ(ToVector(list), (std::vector<int>{7}));
}


TEST(RemoveDuplicatesTests, PreservesFirstOccurrenceOrder)
{
    myList<int> list;

    list.push_back(4);
    list.push_back(2);
    list.push_back(4);
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);
    list.push_back(1);

    list.removeDuplicates();

    EXPECT_EQ(ToVector(list), (std::vector<int>{4, 2, 1, 3}));
}


TEST(RemoveDuplicatesTests, WorksWithStrings)
{
    myList<std::string> list;

    list.push_back("C++");
    list.push_back("Python");
    list.push_back("C++");
    list.push_back("Java");
    list.push_back("Python");

    list.removeDuplicates();

    EXPECT_EQ(ToVector(list), (std::vector<std::string>{"C++", "Python", "Java"}));
}
