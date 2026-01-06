#include "../Ecs/includes/SparseArray.hpp"
#include <gtest/gtest.h>
#include <string>

struct Component {
  int id;
  std::string name;

  Component(int i, std::string n) : id(i), name(std::move(n)) {}

  bool operator==(const Component &other) const { return id == other.id && name == other.name; }
};

TEST(SparseArrayTest, AutoResizeOnAccess) {
  SparseArray<int> array;

  ASSERT_EQ(array.size(), 0);

  array[5] = 42;

  EXPECT_GE(array.size(), 6);
  EXPECT_TRUE(array[5].has_value());
  EXPECT_EQ(array[5].value(), 42);

  EXPECT_FALSE(array[0].has_value());
  EXPECT_FALSE(array[4].has_value());
}

TEST(SparseArrayTest, ConstAccessThrowsOutOfBounds) {
  SparseArray<int> array;
  array[2] = 10;

  const auto &constArray = array;

  EXPECT_EQ(constArray[2].value(), 10);

  EXPECT_THROW(constArray[10], std::out_of_range);
}

TEST(SparseArrayTest, InsertAt) {
  SparseArray<Component> array;
  Component c1(1, "Player");

  array.insert_at(2, c1);
  ASSERT_TRUE(array[2].has_value());
  EXPECT_EQ(array[2]->name, "Player");

  array.insert_at(10, Component(2, "Enemy"));
  EXPECT_EQ(array[10]->name, "Enemy");
  EXPECT_GT(array.size(), 10);
}

TEST(SparseArrayTest, EmplaceAt) {
  SparseArray<Component> array;

  array.emplace_at(5, 99, "Boss");

  ASSERT_TRUE(array[5].has_value());
  EXPECT_EQ(array[5]->id, 99);
  EXPECT_EQ(array[5]->name, "Boss");
}

TEST(SparseArrayTest, EraseComponent) {
  SparseArray<int> array;
  array[3] = 100;

  ASSERT_TRUE(array[3].has_value());

  array.erase(3);

  EXPECT_FALSE(array[3].has_value());
  EXPECT_GE(array.size(), 4);
}

TEST(SparseArrayTest, GetIndex) {
  SparseArray<int> array;
  array[5] = 50;
  array[10] = 100;

  auto &refVal5 = array[5];
  auto &refVal10 = array[10];

  EXPECT_EQ(array.get_index(refVal5), 5);
  EXPECT_EQ(array.get_index(refVal10), 10);

  std::optional<int> externalVal = 50;
  EXPECT_THROW(array.get_index(externalVal), std::runtime_error);
}

TEST(SparseArrayTest, Iterators) {
  SparseArray<int> array;
  array[0] = 1;
  array[1] = 2;
  array[2] = 3;

  int count = 0;
  for (const auto &opt : array) {
    if (opt.has_value()) {
      count++;
    }
  }
  EXPECT_EQ(count, 3);
}

TEST(SparseArrayTest, EraseAndSizeCheck) {
    ecs::sparse_array<int> array;

    array.insert_at(0, 10);
    array.insert_at(5, 20);

    EXPECT_EQ(array.size(), 6);
    EXPECT_TRUE(array[0].has_value());
    EXPECT_FALSE(array[1].has_value());
    EXPECT_TRUE(array[5].has_value());

    array.erase(0);
    EXPECT_EQ(array.size(), 6);
    EXPECT_FALSE(array[0].has_value());

    array.insert_at(0, 99);
    EXPECT_EQ(array[0].value(), 99);
}

TEST(SparseArrayTest, IteratorTraversal) {
    ecs::sparse_array<int> array;
    array.insert_at(0, 1);
    array.insert_at(2, 3);
    
    int count = 0;
    for (auto &val : array) {
        if (val.has_value()) count++;
    }
}