#include <gtest/gtest.h>
#include "order_book.hpp"

TEST(OrderBookTest, addOption_Valid) {
    Order o("1766687120000000000,ABC,B,101,100.5");
    OrderBook book;

    book.addOrder(o);

    EXPECT_EQ(book.getSymbol(), "ABC");

    EXPECT_EQ(book.getDate().year(), std::chrono::year{2025});
    EXPECT_EQ(book.getDate().month(), std::chrono::month{12});
    EXPECT_EQ(book.getDate().day(), std::chrono::day{25});    

    EXPECT_EQ(book.getBuyOrders().at(100.5).quantity, 101);
    EXPECT_EQ(book.getBuyOrders().at(100.5).oldestTimestamp, 1766687120000000000);

    EXPECT_TRUE(book.getSellOrders().empty());
}

TEST(OrderBookTest, getOrderedPrices_Valid) {
    OrderBook book;

    book.addOrder(Order("1766687120000000000,ABC,B,101,100.5"));
    book.addOrder(Order("1766687130000000000,ABC,S,50,99")); 
    book.addOrder(Order("1766687140000000000,ABC,B,200,0"));    
    book.addOrder(Order("1766687150000000000,ABC,S,75,100.5"));

    std::vector<double> prices = book.getOrderedPrices();

    std::vector<double> expected = { 99.0, 100.5 };
    EXPECT_EQ(prices, expected);
}

TEST(OrderBookTest, getMarketSells_Valid) {
    OrderBook book;

    book.addOrder(Order("1766687120000000000,ABC,B,101,100.5"));
    book.addOrder(Order("1766687130000000000,ABC,S,50,0")); 
    book.addOrder(Order("1766687140000000000,ABC,B,200,0")); 
    book.addOrder(Order("1766687150000000000,ABC,S,25,0"));
    book.addOrder(Order("1766687160000000000,ABC,S,75,100.5"));

    EXPECT_EQ(book.getMarketSells(), 75);
}

TEST(OrderBookTest, getTotalBuys_Valid) {
    OrderBook book;

    book.addOrder(Order("1766687120000000000,ABC,B,101,100.5"));
    book.addOrder(Order("1766687130000000000,ABC,S,50,0")); 
    book.addOrder(Order("1766687140000000000,ABC,B,200,0")); 
    book.addOrder(Order("1766687150000000000,ABC,S,25,100.5"));
    book.addOrder(Order("1766687160000000000,ABC,B,75,100.5"));

    EXPECT_EQ(book.getTotalBuys(), 376);
}

TEST(OrderBookTest, isOldestAdmissibleOrderSell_Valid) {
    OrderBook book;

    book.addOrder(Order("1766687150000000000,ABC,B,101,100.5"));
    book.addOrder(Order("1766687130000000000,ABC,S,50,0")); 
    book.addOrder(Order("1766687140000000000,ABC,B,200,0")); 
    book.addOrder(Order("1766687110000000000,ABC,S,25,100"));
    book.addOrder(Order("1766687160000000000,ABC,B,75,99"));

    EXPECT_EQ(book.isOldestAdmissibleOrderSell({99, 100}), true);
}