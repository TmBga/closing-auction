#ifndef ORDER_READER_H
#define ORDER_READER_H

#include "order_book.hpp"

class OrderReader{
    public:
        // Implements the logic to read a CSV (I/0 process)
        static OrderBook readCSV(const std::string& filename);
};

#endif //ORDER_READER_H