#include "engine/Dispatcher.h"
#include "engine/BenchmarkRunner.h"
#include "utils/Printer.h"
#include <iostream>
#include <string>

int main() {
    Dispatcher dispatcher;
    dispatcher.loadData();

    while (true) {
        Printer::banner();
        Printer::menu();

        std::string choice;
        std::getline(std::cin, choice);

        if (std::cin.fail() || std::cin.eof()) {
            Printer::info("Input ended. Exiting GeoX.");
            break;
        }

        if (choice == "1") {
            Printer::divider("SCENARIO A — Autocomplete: Sorted Array vs Trie");
            dispatcher.runAutocomplete(200, true);

        } else if (choice == "2") {
            Printer::divider("SCENARIO B — Nearest POI: Linear vs Quadtree vs KD-Tree");
            dispatcher.runNearestPOI(5000, 200, true);

        } else if (choice == "3") {
            Printer::divider("SCENARIO C — Routing: Binary Heap vs Fibonacci Heap");
            dispatcher.runRouting(400, true);

        } else if (choice == "4") {
            Printer::divider("SCENARIO D — POI Registry: Sorted Array vs AVL Tree");
            dispatcher.runPOIRegistry(3000, true);

        } else if (choice == "5") {
            Printer::divider("SCENARIO E — Road Range Query: Linear vs Segment Tree");
            dispatcher.runRoadRangeQuery(300, true);

        } else if (choice == "6") {
            Printer::divider("SCENARIO F — Address Match: Brute Force vs Suffix Array");
            dispatcher.runAddressMatch(200, true);

        } else if (choice == "7") {
            runFullBenchmark(dispatcher);

        } else if (choice == "8") {
            dispatcher.manualConsole();

        } else if (choice == "9") {
            Printer::info("Exiting GeoX. Goodbye!");
            break;

        } else {
            Printer::error("Invalid option. Try 1-9.");
        }

        std::cout << Color::DIM << "\n  Press Enter to continue..." << Color::RESET;
        if (std::cin.peek() != EOF) std::cin.get();
    }

    return 0;
}
