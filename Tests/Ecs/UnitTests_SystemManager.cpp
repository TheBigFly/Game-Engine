#include "../../Lib/Ecs/Registry/Registry.hpp"
#include "../../Lib/Ecs/Systems/ISystem.hpp"
#include "../../Lib/Ecs/Systems/Manager/System_Manager.hpp"
#include <gtest/gtest.h>
#include <memory>
#include <vector>

class MockSystem : public ISystem {
  public:
    bool was_executed = false;
    int system_id = 0;
    std::vector<int> *order_logger = nullptr;

    MockSystem() = default;

    MockSystem(int id, std::vector<int> *logger) : system_id(id), order_logger(logger) {}

    void tick_run(Registry &registry) override {
        was_executed = true;

        if (order_logger) {
            order_logger->push_back(system_id);
        }
    }
};

class SystemManagerTest : public ::testing::Test {
  protected:
    Registry registry;
    System_Manager manager;
};

TEST_F(SystemManagerTest, RunExecutesAddedSystem) {
    auto mockSys = std::make_shared<MockSystem>();

    manager.add_system(mockSys);

    ASSERT_FALSE(mockSys->was_executed);

    manager.run(registry);

    EXPECT_TRUE(mockSys->was_executed);
}

TEST_F(SystemManagerTest, SystemsExecuteInOrder) {
    std::vector<int> execution_order;

    auto sys1 = std::make_shared<MockSystem>(1, &execution_order);
    auto sys2 = std::make_shared<MockSystem>(2, &execution_order);

    manager.add_system(sys1);
    manager.add_system(sys2);

    manager.run(registry);

    ASSERT_EQ(execution_order.size(), 2);
    EXPECT_EQ(execution_order[0], 1);
    EXPECT_EQ(execution_order[1], 2);
}

TEST_F(SystemManagerTest, EmptyManagerDoesNotCrash) { EXPECT_NO_THROW(manager.run(registry)); }