#include <gtest/gtest.h>
#include "order.hpp"

TEST(OrderTest, SideFromChar_Valid) {
    EXPECT_EQ(sideFromChar('B'), Side::Buy);
    EXPECT_EQ(sideFromChar('S'), Side::Sell);
}

TEST(OrderTest, SideFromChar_Invalid) {
    EXPECT_THROW(sideFromChar('X'), std::invalid_argument);
    EXPECT_THROW(sideFromChar(' '), std::invalid_argument);
}

TEST(OrderTest, Constructor_ValidBuyOrder) {
    std::string line = "1766687120000000000,ABC,B,101,100.5";
    Order order(line);

    EXPECT_EQ(order.getTimestamp(), 1766687120000000000ULL);
    EXPECT_EQ(order.getSymbol(), "ABC");
    EXPECT_EQ(order.getPrice(), 100.5);
    EXPECT_EQ(order.getQuantity(), 101);
    EXPECT_FALSE(order.isSell());
}

TEST(OrderTest, Constructor_ValidSellOrder) {
    std::string line = "1766687120000000001,XYZ,S,50, 99.9";
    Order order(line);

    EXPECT_EQ(order.getTimestamp(), 1766687120000000001ULL);
    EXPECT_EQ(order.getSymbol(), "XYZ");
    EXPECT_EQ(order.getPrice(), 99.9);
    EXPECT_EQ(order.getQuantity(), 50);
    EXPECT_TRUE(order.isSell());
}

TEST(OrderTest, Constructor_MissingField) {
    std::string line = "1672531200,ABC,B,123.45";
    EXPECT_THROW(Order order(line), std::invalid_argument);
}

TEST(OrderTest, Constructor_InvalidNumber) {
    std::string line = "1672531200,ABC,B,abc,100";
    EXPECT_THROW(Order order(line), std::invalid_argument);
}

TEST(OrderTest, Constructor_InvalidSide) {
    std::string line = "1672531200,ABC,X,123.45,100";
    EXPECT_THROW(Order order(line), std::invalid_argument);
}