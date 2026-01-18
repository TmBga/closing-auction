#include "auction_result.hpp"

std::ostream& operator<<(std::ostream& os, const AuctionResult& result) {
    os << "----- " << result.symbol << " ("
       << unsigned(result.date.day()) << "-"
       << unsigned(result.date.month()) << "-"
       << int(result.date.year()) << ") -----" << std::endl;
    os << "Closing price : " << result.closingPrice << std::endl;
    os << "Total crossed volume : " << result.crossedVolume << std::endl;
    os << "Remaining imbalance : " << result.imbalance << std::endl;
    os << "--------------------------------" << std::endl;
    return os;
}