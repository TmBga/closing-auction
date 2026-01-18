#include "order.hpp"

#include <stdexcept>
#include <string>
#include <sstream>
#include <cstdlib>

Side sideFromChar(char c) {
    switch (c) {
        case 'B': return Side::Buy;
        case 'S': return Side::Sell;
        default:
            throw std::invalid_argument("missing or invalid side character.");
    }
}

Order::Order(const std::string& line) {
    if (line.empty()) {
        throw std::invalid_argument("missing line argument.");
    }
    std::stringstream line_stream(line);
    std::string token;

    try {
        if (!std::getline(line_stream, token, ',')) {
            throw std::invalid_argument("missing timestamp.");
        }
        timestamp = std::stoll(token);

        if (!std::getline(line_stream, token, ',')) {
            throw std::invalid_argument("missing symbol.");
        }
        symbol = token;

        if (!std::getline(line_stream, token, ',') || token.empty()){
            throw std::invalid_argument("missing side.");
        }
        side = sideFromChar(token[0]);

        if (!std::getline(line_stream, token, ',')) {
            throw std::invalid_argument("missing quantity.");
        }
        quantity = std::stoi(token);

        if (!std::getline(line_stream, token, ',')){
            throw std::invalid_argument("missing price.");
        }
        price = std::stod(token);

        if (std::getline(line_stream, token, ',')){
            throw std::invalid_argument("too many given arguments.");
        }
    }
    catch (const std::invalid_argument& e) {
        throw std::invalid_argument("invalid CSV format: " + std::string(e.what()));
    }
}

uint64_t Order::getTimestamp() const{
    return timestamp;
}

double Order::getPrice() const{
    return price;
}

std::string Order::getSymbol() const{
    return symbol;
}

uint64_t Order::getQuantity() const{
    return quantity;
}

bool Order::isSell() const {
    return side == Side::Sell;
}