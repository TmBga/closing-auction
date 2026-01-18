#ifndef CLOSING_AUCTION_ENGINE_H
#define CLOSING_AUCTION_ENGINE_H

#include <string>
#include <optional>

#include "auction_result.hpp"
#include "order_book.hpp"

class ClosingAuctionEngine{
    public:
        // Implements the logic to calculate the closing price (business process)
        static AuctionResult computeClosingPrice(const OrderBook& book, const std::optional<double> referencePrice);
};

#endif //CLOSING_AUCTION_ENGINE_H