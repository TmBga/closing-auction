#include "closing_auction.hpp"

#include <iostream>

#include <CLI11.hpp>

int main(int argc, char* argv[]) {
    CLI::App app("Closing auction");

    std::string inputFile;
    std::optional<double> referencePrice;

    app.add_option("-i,--input", inputFile, "Input CSV file") -> required();
    app.add_option("-r,--reference", referencePrice, "Reference price");

    try {
        CLI11_PARSE(app, argc, argv);

        std::cout << ClosingAuction::getClosingPrice(inputFile, referencePrice);

        return EXIT_SUCCESS;
    }
    catch (const CLI::ParseError &e) {
        return app.exit(e);
    }
}
