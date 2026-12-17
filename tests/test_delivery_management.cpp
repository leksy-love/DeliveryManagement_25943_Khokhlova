#include <gtest/gtest.h>
#include "model/delivery_system.h"
#include "model/storage.h"
#include <chrono>
#include <filesystem>
#include <fstream>
#include <string>

using namespace delivery;

// Тесты основной логики системы доставки.
class DeliverySystemTest : public ::testing::Test {
protected:
    DeliverySystem system;
};

TEST_F(DeliverySystemTest, AddsOrdersAndCouriers) {
    int orderId = system.addOrder(
        "Ivan Ivanov",
        "Lenina 10",
        "Pizza"
    );

    int courierId = system.addCourier("Petr Petrov");

    ASSERT_EQ(orderId, 1);
    ASSERT_EQ(courierId, 1);

    ASSERT_EQ(system.getOrders().size(), 1);
    ASSERT_EQ(system.getCouriers().size(), 1);

    EXPECT_EQ(
        system.getOrders()[0].getStatus(),
        OrderStatus::WaitingForCourier
    );

    EXPECT_EQ(
        system.getOrders()[0].getCourierId(),
        -1
    );
}

TEST_F(DeliverySystemTest, CreatesDifferentCourierTypesAndUsesPolymorphism) {
    const int carId = system.addCourier("Car driver", CourierType::Car);
    const int bikeId = system.addCourier("Cyclist", CourierType::Bicycle);
    const int footId = system.addCourier("Walker", CourierType::Foot);

    ASSERT_EQ(system.getCouriers().size(), 3U);

    const Courier* car = system.getCouriers()[0].get();
    const Courier* bike = system.getCouriers()[1].get();
    const Courier* foot = system.getCouriers()[2].get();

    ASSERT_NE(car, nullptr);
    ASSERT_NE(bike, nullptr);
    ASSERT_NE(foot, nullptr);

    EXPECT_EQ(car->getId(), carId);
    EXPECT_EQ(bike->getId(), bikeId);
    EXPECT_EQ(foot->getId(), footId);

    EXPECT_STREQ(car->getTypeName(), "Car");
    EXPECT_STREQ(bike->getTypeName(), "Bicycle");
    EXPECT_STREQ(foot->getTypeName(), "On foot");

    // All objects are accessed through Courier, but virtual dispatch
    // selects the implementation belonging to the actual derived type.
    EXPECT_DOUBLE_EQ(car->calculateDeliveryTime(10.0), 15.0);
    EXPECT_DOUBLE_EQ(bike->calculateDeliveryTime(10.0), 40.0);
    EXPECT_DOUBLE_EQ(foot->calculateDeliveryTime(10.0), 120.0);
}

TEST_F(DeliverySystemTest, AssignsCourierToOrder) {
    int orderId = system.addOrder(
        "Ivan Ivanov", "Lenina 10", "Pizza"
    );

    int courierId = system.addCourier("Petr Petrov");

    EXPECT_TRUE(system.assignCourier(orderId, courierId));

    EXPECT_EQ(
        system.getOrders()[0].getStatus(),
        OrderStatus::CourierAssigned
    );

    EXPECT_EQ(
        system.getOrders()[0].getCourierId(),
        courierId
    );

    EXPECT_FALSE(system.isCourierAvailable(courierId));
}

TEST_F(DeliverySystemTest, CannotAssignUnknownOrderOrCourier) {
    int orderId = system.addOrder(
        "Ivan Ivanov", "Lenina 10", "Pizza"
    );

    int courierId = system.addCourier("Petr Petrov");

    EXPECT_FALSE(system.assignCourier(999, courierId));
    EXPECT_FALSE(system.assignCourier(orderId, 999));
}

TEST_F(DeliverySystemTest, CourierCannotHaveTwoActiveOrders) {
    int firstOrder = system.addOrder(
        "Ivan Ivanov", "Lenina 10", "Pizza"
    );

    int secondOrder = system.addOrder(
        "Petr Petrov", "Mira 5", "Books"
    );

    int courierId = system.addCourier("Courier");

    EXPECT_TRUE(system.assignCourier(firstOrder, courierId));

    EXPECT_FALSE(system.assignCourier(secondOrder, courierId));
}

TEST_F(DeliverySystemTest, CannotAssignCourierToOrderTwice) {
    int orderId = system.addOrder(
        "Ivan Ivanov", "Lenina 10", "Pizza"
    );

    int firstCourier = system.addCourier("First courier");
    int secondCourier = system.addCourier("Second courier");

    EXPECT_TRUE(system.assignCourier(orderId, firstCourier));

    EXPECT_FALSE(system.assignCourier(orderId, secondCourier));
}

TEST_F(DeliverySystemTest, UpdatesOrderStatusInCorrectSequence) {
    int orderId = system.addOrder(
        "Ivan Ivanov", "Lenina 10", "Pizza"
    );

    int courierId = system.addCourier("Courier");

    // Нельзя начать доставку без назначения курьера.
    EXPECT_FALSE(
        system.updateOrderStatus(orderId, OrderStatus::InTransit)
    );

    ASSERT_TRUE(system.assignCourier(orderId, courierId));

    // Нельзя сразу завершить доставку.
    EXPECT_FALSE(
        system.updateOrderStatus(orderId, OrderStatus::Delivered)
    );

    EXPECT_TRUE(
        system.updateOrderStatus(orderId, OrderStatus::InTransit)
    );

    EXPECT_EQ(
        system.getOrders()[0].getStatus(),
        OrderStatus::InTransit
    );

    EXPECT_TRUE(
        system.updateOrderStatus(orderId, OrderStatus::Delivered)
    );

    EXPECT_EQ(
        system.getOrders()[0].getStatus(),
        OrderStatus::Delivered
    );
}

TEST_F(DeliverySystemTest, CourierBecomesAvailableAfterDelivery) {
    int firstOrder = system.addOrder(
        "Ivan Ivanov", "Lenina 10", "Pizza"
    );

    int secondOrder = system.addOrder(
        "Petr Petrov", "Mira 5", "Books"
    );

    int courierId = system.addCourier("Courier");

    ASSERT_TRUE(system.assignCourier(firstOrder, courierId));

    EXPECT_FALSE(system.isCourierAvailable(courierId));

    ASSERT_TRUE(
        system.updateOrderStatus(firstOrder, OrderStatus::InTransit)
    );

    ASSERT_TRUE(
        system.updateOrderStatus(firstOrder, OrderStatus::Delivered)
    );

    EXPECT_TRUE(system.isCourierAvailable(courierId));

    EXPECT_TRUE(system.assignCourier(secondOrder, courierId));
}

// Тесты сохранения и загрузки данных.
class StorageTest : public ::testing::Test {
protected:
    std::filesystem::path testDirectory;

    void SetUp() override {
        const auto timestamp =
            std::chrono::steady_clock::now()
                .time_since_epoch()
                .count();

        testDirectory =
            std::filesystem::temp_directory_path() /
            ("DeliveryManagementTests_" +
             std::to_string(timestamp));

        std::filesystem::create_directories(testDirectory);
    }

    void TearDown() override {
        std::error_code error;
        std::filesystem::remove_all(testDirectory, error);
    }

    std::string filePath() const {
        return (testDirectory / "user_data.txt").string();
    }
};

TEST_F(StorageTest, SavesAndLoadsData) {
    DeliverySystem original;

    int courierId = original.addCourier("Petr Petrov");

    int orderId = original.addOrder(
        "Ivan Ivanov",
        "Lenina 10",
        "Pizza"
    );

    ASSERT_TRUE(original.assignCourier(orderId, courierId));

    ASSERT_TRUE(
        original.updateOrderStatus(orderId, OrderStatus::InTransit)
    );

    ASSERT_TRUE(Storage::save(filePath(), original));

    DeliverySystem loaded;

    ASSERT_TRUE(Storage::load(filePath(), loaded));

    ASSERT_EQ(loaded.getCouriers().size(), 1);
    ASSERT_EQ(loaded.getOrders().size(), 1);

    EXPECT_EQ(
        loaded.getCouriers()[0]->getName(),
        "Petr Petrov"
    );

    EXPECT_EQ(
        loaded.getOrders()[0].getCustomerName(),
        "Ivan Ivanov"
    );

    EXPECT_EQ(
        loaded.getOrders()[0].getAddress(),
        "Lenina 10"
    );

    EXPECT_EQ(
        loaded.getOrders()[0].getContents(),
        "Pizza"
    );

    EXPECT_EQ(
        loaded.getOrders()[0].getStatus(),
        OrderStatus::InTransit
    );

    EXPECT_EQ(
        loaded.getOrders()[0].getCourierId(),
        courierId
    );
}

TEST_F(StorageTest, LoadsDeliveredOrderCorrectly) {
    DeliverySystem original;

    int courierId = original.addCourier("Courier");

    int orderId = original.addOrder(
        "Ivan Ivanov", "Lenina 10", "Pizza"
    );

    ASSERT_TRUE(original.assignCourier(orderId, courierId));

    ASSERT_TRUE(
        original.updateOrderStatus(orderId, OrderStatus::InTransit)
    );

    ASSERT_TRUE(
        original.updateOrderStatus(orderId, OrderStatus::Delivered)
    );

    ASSERT_TRUE(Storage::save(filePath(), original));

    DeliverySystem loaded;

    ASSERT_TRUE(Storage::load(filePath(), loaded));

    ASSERT_EQ(loaded.getOrders().size(), 1);

    EXPECT_EQ(
        loaded.getOrders()[0].getStatus(),
        OrderStatus::Delivered
    );

    EXPECT_TRUE(loaded.isCourierAvailable(courierId));
}

TEST_F(StorageTest, SavesAndLoadsCourierTypes) {
    DeliverySystem original;
    original.addCourier("Driver", CourierType::Car);
    original.addCourier("Cyclist", CourierType::Bicycle);
    original.addCourier("Walker", CourierType::Foot);

    ASSERT_TRUE(Storage::save(filePath(), original));

    DeliverySystem loaded;
    ASSERT_TRUE(Storage::load(filePath(), loaded));
    ASSERT_EQ(loaded.getCouriers().size(), 3U);

    EXPECT_EQ(loaded.getCouriers()[0]->getType(), CourierType::Car);
    EXPECT_EQ(loaded.getCouriers()[1]->getType(), CourierType::Bicycle);
    EXPECT_EQ(loaded.getCouriers()[2]->getType(), CourierType::Foot);
}

TEST_F(StorageTest, LoadsLegacyV1CourierAsBicycle) {
    {
        std::ofstream file(filePath());
        file << "DELIVERY_DATA_V1\n"
             << "1\n"
             << "1 \"Legacy courier\"\n"
             << "0\n";
    }

    DeliverySystem loaded;
    ASSERT_TRUE(Storage::load(filePath(), loaded));
    ASSERT_EQ(loaded.getCouriers().size(), 1U);
    EXPECT_EQ(loaded.getCouriers()[0]->getType(), CourierType::Bicycle);
}


TEST_F(StorageTest, BundledDemoFixtureContainsUsableSampleData) {
    DeliverySystem demo;
    ASSERT_TRUE(Storage::load(Storage::bundledDemoDataPath(), demo));

    ASSERT_EQ(demo.getCouriers().size(), 3U);
    ASSERT_EQ(demo.getOrders().size(), 5U);
    EXPECT_EQ(demo.getCouriers()[0]->getType(), CourierType::Car);
    EXPECT_EQ(demo.getCouriers()[1]->getType(), CourierType::Bicycle);
    EXPECT_EQ(demo.getCouriers()[2]->getType(), CourierType::Foot);
    EXPECT_EQ(demo.getOrders()[0].getStatus(), OrderStatus::WaitingForCourier);
    EXPECT_EQ(demo.getOrders()[1].getStatus(), OrderStatus::CourierAssigned);
    EXPECT_EQ(demo.getOrders()[2].getStatus(), OrderStatus::InTransit);
    EXPECT_EQ(demo.getOrders()[3].getStatus(), OrderStatus::Delivered);
}

TEST_F(StorageTest, ReturnsFalseForMissingFile) {
    DeliverySystem system;

    EXPECT_FALSE(
        Storage::load(
            (testDirectory / "missing.txt").string(),
            system
        )
    );
}

TEST_F(StorageTest, ReturnsFalseForInvalidFile) {
    const std::string path = filePath();

    {
        std::ofstream file(path);
        file << "INVALID_DATA";
    }

    DeliverySystem system;

    EXPECT_FALSE(Storage::load(path, system));
    EXPECT_TRUE(system.getOrders().empty());
    EXPECT_TRUE(system.getCouriers().empty());
}
