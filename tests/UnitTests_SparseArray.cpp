#include <gtest/gtest.h>
#include <string>
#include "../Ecs/includes/SparseArray.hpp" 


TEST(SparseArrayTest, InitializationAndEmpty) {
    SparseArray<int> array;
    
    EXPECT_EQ(array.size(), 0);
    EXPECT_TRUE(array.empty());
}

TEST(SparseArrayTest, InsertAtResizesAutomatically) {
    SparseArray<int> array;

    array.insert_at(5, 42);

    EXPECT_GE(array.size(), 6);
    ASSERT_TRUE(array[5].has_value());
    EXPECT_EQ(array[5].value(), 42);

    EXPECT_FALSE(array[0].has_value());
    EXPECT_FALSE(array[4].has_value());
}

TEST(SparseArrayTest, OperatorBracketResizes) {
    SparseArray<std::string> array;

    array[2] = std::string("Hello");

    EXPECT_GE(array.size(), 3);
    EXPECT_EQ(array[2].value(), "Hello");
}

TEST(SparseArrayTest, OperatorBracketConstThrows) {
    SparseArray<int> array;
    array.insert_at(0, 10);

    const SparseArray<int>& const_array = array;

    EXPECT_EQ(const_array[0].value(), 10);

    EXPECT_THROW(const_array[99], std::out_of_range);
}

TEST(SparseArrayTest, EraseElement) {
    SparseArray<int> array;
    array.insert_at(10, 100);

    ASSERT_TRUE(array[10].has_value());

    array.erase(10);

    EXPECT_FALSE(array[10].has_value());
    
    EXPECT_NO_THROW(array.erase(999));
}

TEST(SparseArrayTest, EmplaceAt) {
    SparseArray<std::pair<int, int>> array;

    array.emplace_at(1, 10, 20);

    ASSERT_TRUE(array[1].has_value());
    EXPECT_EQ(array[1]->first, 10);
    EXPECT_EQ(array[1]->second, 20);
    
    array.emplace_at(1, 99, 99);
    EXPECT_EQ(array[1]->first, 99);
}

TEST(SparseArrayTest, GetIndex) {
    SparseArray<int> array;
    array.insert_at(5, 500);

    auto& val_ref = array[5];

    EXPECT_EQ(array.get_index(val_ref), 5);
}

TEST(SparseArrayTest, GetIndexThrow) {
    SparseArray<int> array1;
    SparseArray<int> array2;
    
    array1.insert_at(0, 10);
    array2.insert_at(0, 20);

    auto& val_from_array2 = array2[0];

    EXPECT_THROW(array1.get_index(val_from_array2), std::runtime_error);
}

TEST(SparseArrayTest, Iterators) {
    SparseArray<int> array;
    array.insert_at(0, 1);
    array.insert_at(2, 2);

    int count = 0;
    int values_sum = 0;

    for (auto& val : array) {
        count++;
        if (val.has_value()) {
            values_sum += val.value();
        }
    }

    EXPECT_EQ(count, 3);
    EXPECT_EQ(values_sum, 3);
}