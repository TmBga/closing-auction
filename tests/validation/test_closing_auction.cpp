#include <gtest/gtest.h>
#include "closing_auction.hpp"

TEST(ClosingAuctionValidation, EmptyOrderBook)
{
    auto result = ClosingAuction::getClosingPrice(
        "tests/data/empty.csv",
        std::nullopt
    );

    EXPECT_EQ(0, result.closingPrice);
}

TEST(ClosingAuctionValidation, IllFormedOrderBook)
{
    auto result = ClosingAuction::getClosingPrice(
        "tests/data/ill_formed.csv",
        std::nullopt
    );

    EXPECT_EQ(0, result.closingPrice);
}

TEST(ClosingAuctionValidation, OnlyBuyOrders)
{
    auto result = ClosingAuction::getClosingPrice(
        "tests/data/only_buyers.csv",
        std::nullopt
    );

    EXPECT_EQ(0, result.closingPrice);
}

TEST(ClosingAuctionValidation, OnlyMarketOrders)
{
    auto result = ClosingAuction::getClosingPrice(
        "tests/data/only_market.csv",
        std::nullopt
    );

    EXPECT_EQ(0, result.closingPrice);
}

TEST(ClosingAuctionValidation, NoPriceCrossing)
{
    auto result = ClosingAuction::getClosingPrice(
        "tests/data/no_fit.csv",
        std::nullopt
    );

    EXPECT_EQ(0, result.closingPrice);
}

TEST(ClosingAuctionValidation, ValidOrderBook)
{
    auto result = ClosingAuction::getClosingPrice(
        "tests/data/ABC.csv",
        std::nullopt
    );

    EXPECT_EQ(99, result.closingPrice);
    EXPECT_EQ("ABC", result.symbol);
    EXPECT_EQ(result.date.year(), std::chrono::year{2025});
    EXPECT_EQ(result.date.month(), std::chrono::month{12});
    EXPECT_EQ(result.date.day(), std::chrono::day{25});
    EXPECT_EQ(370, result.crossedVolume);
    EXPECT_EQ(150, result.imbalance);
}
