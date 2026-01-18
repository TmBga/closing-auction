#include "closing_auction.hpp"

#include "order_reader.hpp"
#include "closing_auction_engine.hpp"

#include <iostream>

AuctionResult ClosingAuction::getClosingPrice(const std::string& filename, const std::optional<double> referencePrice) {
    try {
        OrderBook book = OrderReader::readCSV(filename);
        return ClosingAuctionEngine::computeClosingPrice(book, referencePrice);
    } 
    catch (const std::exception& e) {
        std::cerr << "Error while computing closing price: " << e.what() << std::endl;

        return AuctionResult{
            "N.A",
            std::chrono::year_month_day{std::chrono::year{0}, std::chrono::month{1}, std::chrono::day{1}}, // date "nulle" valide
            0,
            0,
            0
        };
    }
    // catch any unknown error
    catch (...) {
        std::cerr << "Unknown issue while computing closing price." << std::endl;
        return AuctionResult{
            "N.A",
            std::chrono::year_month_day{std::chrono::year{0}, std::chrono::month{1}, std::chrono::day{1}},
            0,
            0,
            0
        };
    }
}