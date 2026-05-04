#include "BenchmarkRunner.h"
#include "../utils/Printer.h"
#include <iostream>
#include <iomanip>

void runFullBenchmark(Dispatcher& dispatcher) {
    Printer::divider("RUNNING FULL BENCHMARK — ALL 6 SCENARIOS");

    Printer::info("Scenario A — Autocomplete     (200 queries)");
    auto rA = dispatcher.runAutocomplete(200, false);

    Printer::info("Scenario B — Nearest POI      (5000 POIs, 200 queries)");
    auto rB = dispatcher.runNearestPOI(5000, 200, false);

    Printer::info("Scenario C — Route Priority   (400 nodes)");
    auto rC = dispatcher.runRouting(400, false);

    Printer::info("Scenario D — POI Registry     (3000 insertions)");
    auto rD = dispatcher.runPOIRegistry(3000, false);

    Printer::info("Scenario E — Road Range Query (300 queries)");
    auto rE = dispatcher.runRoadRangeQuery(300, false);

    Printer::info("Scenario F — Address Match    (200 queries)");
    auto rF = dispatcher.runAddressMatch(200, false);

    std::cout << "\n" << Color::CYAN
              << "  ============================================================\n"
              << "              G E O X  v1.0 — BENCHMARK REPORT\n"
              << "      [Google Maps Algorithms  vs  DS-II Advanced Structures]\n"
              << "  ============================================================\n"
              << Color::RESET;

    auto row = [](const std::string& label, const std::string& old_, const std::string& new_,
                  double spd) {
        std::cout << Color::WHITE  << "  " << std::left << std::setw(28) << label
                  << Color::RED    << std::setw(18) << old_
                  << Color::GREEN  << std::setw(18) << new_
                  << Color::YELLOW << std::fixed << std::setprecision(1) << spd << "x\n"
                  << Color::RESET;
    };

    std::cout << Color::DIM
              << "  " << std::left << std::setw(28) << "Scenario"
              << std::setw(18) << "Old (Google maps)"
              << std::setw(18) << "New (DS-II)"
              << "Speedup\n"
              << "  " << std::string(68, '-') << "\n"
              << Color::RESET;

    row("A: Autocomplete",
        std::to_string(rA.avgSortedMs).substr(0,6)+" ms",
        std::to_string(rA.avgTrieMs).substr(0,6)+" ms",
        rA.speedup);

    row("B: Nearest POI (vs Linear)",
        std::to_string(rB.avgLinearMs).substr(0,6)+" ms",
        std::to_string(rB.avgKDMs).substr(0,6)+" ms",
        rB.speedupKDvsLinear);

    row("B: Nearest POI (vs Quadtree)",
        std::to_string(rB.avgQTMs).substr(0,6)+" ms",
        std::to_string(rB.avgKDMs).substr(0,6)+" ms",
        rB.speedupKDvsQT);

    row("C: Routing (Dijkstra)",
        std::to_string(rC.binaryMs).substr(0,6)+" ms",
        std::to_string(rC.fibMs).substr(0,6)+" ms",
        rC.speedup);

    row("D: POI Registry",
        std::to_string(rD.sortedArrayMs).substr(0,6)+" ms",
        std::to_string(rD.avlMs).substr(0,6)+" ms",
        rD.speedup);

    row("E: Road Range Query",
        std::to_string(rE.avgLinearMs).substr(0,6)+" ms",
        std::to_string(rE.avgSegMs).substr(0,6)+" ms",
        rE.speedup);

    row("F: Address Matching",
        std::to_string(rF.avgBruteMs).substr(0,6)+" ms",
        std::to_string(rF.avgSAMs).substr(0,6)+" ms",
        rF.speedup);

    std::cout << Color::CYAN
              << "  ============================================================\n"
              << Color::RESET << "\n";
}
