#include "order_book.hpp"

#include <unordered_set>
#include <algorithm>
#include <limits>

std::string OrderBook::getSymbol() const {
    return symbol;
}

std::chrono::year_month_day OrderBook::getDate() const{
    return date;
}

std::unordered_map<double, OrderBucketInfo> OrderBook::getSellOrders() const{
    return sellOrders;
}

std::unordered_map<double, OrderBucketInfo> OrderBook::getBuyOrders() const{
    return buyOrders;
}

void OrderBook::addOrder(const Order& order) {
    if (symbol.empty()) {
        symbol = order.getSymbol();
    }

    if (!date.ok()) {
        // transformation from timestamp in nanoseconds into time_point
        auto timePoint = std::chrono::system_clock::time_point(
            std::chrono::duration_cast<std::chrono::system_clock::duration>(
                std::chrono::nanoseconds(order.getTimestamp())
            )
        );

        date = std::chrono::year_month_day(std::chrono::floor<std::chrono::days>(timePoint));
    }

    
    auto& target = order.isSell() ? sellOrders[order.getPrice()] : buyOrders[order.getPrice()];

    target.quantity += order.getQuantity();

    if (order.getTimestamp() > target.oldestTimestamp) {
        target.oldestTimestamp = order.getTimestamp();
    }
}

void OrderBook::checkValidity() const {
    if (buyOrders.empty()) {
        throw std::runtime_error("order book has no buyers");
    }
    if (sellOrders.empty()) {
        throw std::runtime_error("order book has no sellers");
    }

    bool hasLimitOrder = false;
    for (const auto& [price, _] : buyOrders)
        if (price > 0) hasLimitOrder = true;
    for (const auto& [price, _] : sellOrders)
        if (price > 0) hasLimitOrder = true;

    if (!hasLimitOrder) {
        throw std::runtime_error("order book contains only market orders");
    }

    double bestBuy  = std::numeric_limits<double>::lowest();
    double bestSell = std::numeric_limits<double>::max();

    for (const auto& [price, _] : buyOrders)
        bestBuy = std::max(bestBuy, price);
    for (const auto& [price, _] : sellOrders)
        bestSell = std::min(bestSell, price);

    if (bestBuy < bestSell) {
        throw std::runtime_error("no trade possible");
    }
}

std::vector<double> OrderBook::getOrderedPrices() const {
    std::unordered_set<double> priceSet;

    for (const auto& [price, _] : buyOrders) {
        if (price != 0.0) {
            priceSet.insert(price);
        }
    }

    for (const auto& [price, _] : sellOrders) {
        if (price != 0.0) {
            priceSet.insert(price);
        }
    }

    std::vector<double> prices(priceSet.begin(), priceSet.end());

    std::sort(prices.begin(), prices.end());

    return prices;
}

int OrderBook::getMarketSells() const {
    auto it = sellOrders.find(0.0);
    if (it != sellOrders.end()) {
        return it->second.quantity;
    }
    return 0;
}

int OrderBook::getTotalBuys() const {
    int result = 0;
    for (const auto& [_, info] : buyOrders) {
        result += info.quantity;
        }
    return result;
}

bool OrderBook::isOldestAdmissibleOrderSell(const std::vector<double>& prices) const {
    uint64_t oldestTimestamp = std::numeric_limits<uint64_t>::max();;
    bool oldestIsSell = false;

    double maxPrice = *std::max_element(prices.begin(), prices.end());
    double minPrice = *std::min_element(prices.begin(), prices.end());

    for (const auto& [p, info] : sellOrders) {
        if ((p == 0.0 || p <= minPrice) && info.oldestTimestamp < oldestTimestamp) {
            oldestTimestamp = info.oldestTimestamp;
            oldestIsSell = true;
        }
    }

    for (const auto& [p, info] : buyOrders) {
        if ((p == 0.0 || p >= maxPrice) && info.oldestTimestamp < oldestTimestamp) {
            oldestTimestamp = info.oldestTimestamp;
            oldestIsSell = false;
        }
    }

    return oldestIsSell;
}
