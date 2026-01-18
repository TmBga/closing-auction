# Aplo technical test - ClosingAuction

## Overview

The **ClosingAuction** project implements a closing price calculation engine for financial instruments using order book data.  
The program reads CSV files containing orders, computes the closing price and outputs a structured result containing:

- Instrument symbol
- Trading date
- Closing price
- Crossed volume
- Market imbalance

---

## Requirements for compilation

- **C++ compiler** supporting C++23
- **CMake ≥ 3.20**

If these requirements are not met, the two main binaries (`auction` and `run_tests`) are already provided in the `bin/` directory, so you can still run the tests and launch the algorithm without building from source.

## Project Structure

```
.
├── CMakeLists.txt # Build configuration
├── README.md # Project documentation
├── data/ # General test CSV files 
├── extern/ # Header files of extern libraries
├── include/ # Header files
├── src/
│ ├── auction_result.cpp # Formatting and displaying results
│ ├── closing_auction.cpp # Facade for closing price calculation (would be the only function shown in an API)
│ ├── closing_engine.cpp # Core calculation engine
│ ├── order_book.cpp # Order book management
│ ├── order_reader.cpp # CSV file reading
│ └── order.cpp # Individual order representation
├── tests/
│ └── unit/ # Unit tests (for class functions)
│ └── data/ # Validation tests CSV files
│ └── validation/ # Validation tests (for facade functions)
└── bin/ # Compiled executables
```

## Compile the project

```bash
>> cmake -B build && cmake --build build


-- The CXX compiler identification is AppleClang 17.0.0.17000603
...
[100%] Linking CXX static library ../../../lib/libgmock_main.a
[100%] Built target gmock_main
```

Executables will be placed in bin/:

`auction` → main program

`run_tests` → run unit & validation tests

```bash
>> ./bin/run_tests

[==========] Running 18 tests from 3 test suites.
[----------] Global test environment set-up.
...
[----------] Global test environment tear-down
[==========] 18 tests from 3 test suites ran. (3 ms total)
[  PASSED  ] 18 tests.
```

## Usage of the program

```bash
>> ./bin/auction -i <path_to_input_file> -r OPTIONAL<reference_price>
```

The program usage can also be displayed by running:

```bash
>> ./bin/auction --help
```

**Output example :**

```bash
>> ./bin/auction -i "data/AAPL.csv"

----- AAPL (29-05-2018) -----
Closing price : 270.39
Total crossed volume : 100
Remaining imbalance : 100
----------------------------
```

## Implementation choices

### Tie breaker : oldest eligible oder

The tie-breaking rule states that the lowest price is selected if the oldest eligible order is a buy, and the highest price is selected if the oldest eligible order is a sell.

However, the notion of *order eligibility* depends on the price. This dependency introduces an ambiguity in the rule definition.

This issue is illustrated by the example provided in `tests/data/ABC.csv`. When no reference price is supplied, two candidate prices (99 and 100) both maximize the crossed volume while minimizing the imbalance.

- At price **99**, the oldest eligible order is a **sell**.

- At price **100**, the oldest eligible order is a **buy**.

This creates an inconsistency: applying the rule independently to each price leads to contradictory outcomes. To resolve this ambiguity, the chosen approach is to identify the oldest order that remains eligible across all candidate prices, and apply the tie-breaking rule based on that order.

In the example above, the last order eligible for all candidate prices is a **buy order**. According to the rule, the **lowest price is therefore selected**, resulting in a **closing price of 99**.

### Error handling

As it seems to be required by the specification, the algorithm **always returns a non-empty result object**.  If an error occurs during the processing (invalid input data, inconsistent order book, or calculation failure), the error message is displayed and a result object is still returned, with the closing price set to 0.

##### Example output :

```bash
>> ./bin/auction -i "data/error.csv"

Error while computing closing price: cannot open file: data/error.csv
----- N.A (01-01-0) -----
Closing price : 0
Total crossed volume : 0
Remaining imbalance : 0
--------------------------------
```

##### Errors handled :

Currently, the algorithm is able to handle the following error cases:

- CLI parsing errors

- Invalid file paths

- Ill-formed CSV files

- Missing market orders

- Only market orders, making it impossible to compute a closing price

- Only buyers or only sellers, resulting in an invalid order book 

- No compatible buyers and sellers, meaning no possible trade can occur 

In the last case, this situation is considered an error. When multiple candidate prices yield the same matched quantity, the tie-breaking rule relies on orders that are commonly eligible across all candidate prices. Since no such common eligible orders exist in this scenario, the tie-breaking rule cannot be applied, and the algorithm is therefore unable to determine a unique closing price.

## Future Perspectives

- **Extend algorithm support**: currently, the engine processes one symbol for a single trading day per CSV and can only fetch data from CSV files, which is not optimal. 

- **Expose the algorithm through an API**, allowing it to be executed on a remote server and used by external applications or services.

- **Known limitation**: the case where two orders share exactly the same timestamp (a highly unlikely but possible scenario) is not explicitly handled. In this situation, no error is raised, but the final tie-breaking step may be applied in a non-deterministic manner.

## Author

BOUGUERRA Thomas