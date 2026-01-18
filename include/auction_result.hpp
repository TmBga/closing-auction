#ifndef AUCTION_RESULT_H
#define AUCTION_RESULT_H

#include <string>
#include <chrono>
#include <cstdint>
#include <ostream>

struct AuctionResult {
    // symbol of the asset
    std::string symbol;

    // date of trading
    std::chrono::year_month_day date;

    // closing price of the asset
    double     closingPrice;

    // quantity of asset that could be exchanged at that price
    uint64_t    crossedVolume;
    
    // quantity of demand that remains unfilled at this price (positive for buy surplus)
    int64_t     imbalance;
};

// Overload of stream insertion operarot for AuctionResult
std::ostream& operator<<(std::ostream& os, const AuctionResult& result);

#endif