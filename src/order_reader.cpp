#include "order_reader.hpp"

#include <fstream>

OrderBook OrderReader::readCSV(const std::string& filename) {
    OrderBook book;

    std::ifstream file(filename);
    if (!file.is_open()) throw std::runtime_error("cannot open file: " + filename);

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        Order order(line);
        book.addOrder(order);
    }

    return book;
}