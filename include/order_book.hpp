#ifndef ORDER_BOOK_H
#define ORDER_BOOK_H

#include <chrono>
#include <string>
#include <unordered_map>
#include <vector>

#include "order.hpp"

struct OrderBucketInfo {
    uint64_t quantity;
    uint64_t oldestTimestamp;
};

class OrderBook {
    private:
        // symbol of the asset
        std::string symbol;

        // trading date
        std::chrono::year_month_day date;

        // map for each price the information of sell orders 
        std::unordered_map<double, OrderBucketInfo> sellOrders;

        // map for each price the information of buy orders 
        std::unordered_map<double, OrderBucketInfo> buyOrders;
    public:
        // getters
        std::unordered_map<double, OrderBucketInfo> getSellOrders() const;
        std::unordered_map<double, OrderBucketInfo> getBuyOrders() const;
        std::string getSymbol() const;
        std::chrono::year_month_day getDate() const;

        void addOrder(const Order& order);

        void checkValidity() const;

        // return all prices (buy orders & sell orders) by ascending order
        std::vector<double> getOrderedPrices() const;

        int getMarketSells() const;

        int getTotalBuys() const;

        bool isOldestAdmissibleOrderSell(const std::vector<double>& prices) const;
};

#endif //ORDER_BOOK_H