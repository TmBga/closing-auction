#ifndef CLOSING_AUCTION_H 
#define CLOSING_AUCTION_H

#include <string>
#include <optional>

#include "auction_result.hpp"

class ClosingAuction{
    public:
        // facade for the compution of closing price
        static AuctionResult getClosingPrice(const std::string& filename, const std::optional<double> referencePrice);
};

#endif //CLOSING_AUCTION_H