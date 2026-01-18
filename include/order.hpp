#ifndef ORDER_H 
#define ORDER_H

#include <string>
#include <cstdint>

enum class Side { Buy, Sell };

Side sideFromChar(char c);

class Order {
    public:
        // Constructor of order from a line of the CSV file
        explicit Order(const std::string& line);

        // getters
        uint64_t getTimestamp() const;
        double getPrice() const;
        std::string getSymbol() const;
        uint64_t getQuantity() const;
        bool isSell() const;
    private:
        uint64_t timestamp;
        std::string symbol;
        Side side;
        double price;
        uint64_t quantity;
};

#endif //ORDER_H