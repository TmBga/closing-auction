#include "closing_auction_engine.hpp"

#include <stdexcept>
#include <chrono>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <iostream>

AuctionResult ClosingAuctionEngine::computeClosingPrice(
    const OrderBook& book,
    std::optional<double> referencePrice)
{
    book.checkValidity();

    std::vector<double> prices = book.getOrderedPrices();

    std::vector<double> bestPrices;

    const auto& sells = book.getSellOrders();
    const auto& buys = book.getBuyOrders();

    // at price = 0 only the seller at the market price accept to sell
    int cumSells = book.getMarketSells();

    // at price = 0 all buyers want to buy
    int cumBuys = book.getTotalBuys();
    
    // variable to keep in memory the quantity of buy orders from the last price, 
    // that would be take away only for the next price
    int anterior_buys = 0;
    
    int crossedVolume = 0;
    int maxCrossedVolume = 0;
    
    int imbalance = 0;
    int minImbalance = 0;

    for (double price : prices){
        auto sellIt = sells.find(price);
        if (sellIt != sells.end()) {
            cumSells += sellIt->second.quantity;
        }

        cumBuys -= anterior_buys;

        auto buyIt = buys.find(price);
        if (buyIt != buys.end()) {
            anterior_buys = buyIt->second.quantity; 
        }

        crossedVolume = std::min(cumSells, cumBuys);

        if (crossedVolume > maxCrossedVolume){
            bestPrices.clear();
            bestPrices.push_back(price);
            maxCrossedVolume = crossedVolume;

            // reinitialize the imbalance
            minImbalance = cumBuys - cumSells;
        } else if (crossedVolume == maxCrossedVolume){
            imbalance = cumBuys - cumSells;
            if (std::abs(imbalance) < std::abs(minImbalance)){
                bestPrices.clear();
                bestPrices.push_back(price);
                minImbalance = imbalance;

            } else if (std::abs(imbalance) == std::abs(minImbalance)){
                bestPrices.push_back(price);
            }
        } else {
            // no need to continue the algorithm: the crossedVolume function is quasi-concave,
            // once a decrease occurs, no increase is possible after.
            break;
        }
    }

    std::vector<double> closest;

    if (referencePrice) {
        double minDist = std::numeric_limits<double>::max();
        for (double price : bestPrices) {
            double dist = std::abs(price - *referencePrice);
            if (dist < minDist) {
                minDist = dist;
                closest.clear();
                closest.push_back(price);
            } else if (dist == minDist) {
                closest.push_back(price);
            }
        }
    } else {
        closest = bestPrices;
    }

    double closingPrice;

    if (book.isOldestAdmissibleOrderSell(bestPrices)){
        closingPrice = *std::max_element(closest.begin(), closest.end());
    } else {
        closingPrice = *std::min_element(closest.begin(), closest.end());
    }

    AuctionResult result;
    result.symbol = book.getSymbol();
    result.date = book.getDate();
    result.closingPrice = closingPrice;
    result.crossedVolume = maxCrossedVolume;
    result.imbalance = minImbalance;

    return result;
}