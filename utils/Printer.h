#ifndef PRINTER_H
#define PRINTER_H

#include <iostream>
#include <iomanip>
#include <string>

namespace Color {
    const std::string RESET   = "\033[0m";
    const std::string RED     = "\033[1;31m";
    const std::string GREEN   = "\033[1;32m";
    const std::string YELLOW  = "\033[1;33m";
    const std::string BLUE    = "\033[1;34m";
    const std::string MAGENTA = "\033[1;35m";
    const std::string CYAN    = "\033[1;36m";
    const std::string WHITE   = "\033[1;37m";
    const std::string DIM     = "\033[2m";
    const std::string BOLD    = "\033[1m";
}

namespace Printer {

    inline void banner() {
        std::cout << Color::CYAN
                  << "\n  =============================================\n"
                  << "            G E O X   v1.0\n"
                  << "     Mini Google Maps Backend Engine\n"
                  << "   [8 DS-II Structures | Real vs Advanced]\n"
                  << "  =============================================\n"
                  << Color::RESET << "\n";
    }

    inline void menu() {
        std::cout << Color::WHITE
                  << "  [1] Scenario A - Autocomplete     (Sorted Array   vs  Trie)\n"
                  << "  [2] Scenario B - Nearest POI      (Linear Scan    vs  KD-Tree  vs  Quadtree)\n"
                  << "  [3] Scenario C - Route Priority   (Binary Heap    vs  Fibonacci Heap)\n"
                  << "  [4] Scenario D - POI Registry     (Sorted Array   vs  AVL Tree)\n"
                  << "  [5] Scenario E - Road Range Query (Linear Scan    vs  Segment Tree)\n"
                  << "  [6] Scenario F - Address Match    (Brute Force    vs  Suffix Array)\n"
                  << "  [7] Full Benchmark Report\n"
                  << "  [8] Manual Console\n"
                  << "  [9] Exit\n"
                  << Color::RESET
                  << Color::DIM << "  =============================================\n" << Color::RESET
                  << Color::YELLOW << "  Select> " << Color::RESET;
    }

    inline void divider(const std::string& title = "") {
        if (title.empty()) {
            std::cout << Color::DIM << "  ----------------------------------------\n" << Color::RESET;
        } else {
            std::cout << "\n" << Color::CYAN
                      << "  ========== " << title << " ==========\n"
                      << Color::RESET;
        }
    }

    inline void info(const std::string& msg) {
        std::cout << Color::BLUE  << "  [INFO] " << Color::RESET << msg << "\n";
    }
    inline void success(const std::string& msg) {
        std::cout << Color::GREEN << "  [OK]   " << Color::RESET << msg << "\n";
    }
    inline void warn(const std::string& msg) {
        std::cout << Color::YELLOW << "  [WARN] " << Color::RESET << msg << "\n";
    }
    inline void error(const std::string& msg) {
        std::cout << Color::RED   << "  [ERR]  " << Color::RESET << msg << "\n";
    }

    inline void oldResult(const std::string& label, const std::string& result,
                          double timeMs, const std::string& extra = "") {
        std::cout << Color::RED << "    [" << std::left << std::setw(16) << label + "]"
                  << Color::RESET << result
                  << Color::DIM  << "  | " << std::fixed << std::setprecision(4)
                  << timeMs << " ms" << (extra.empty() ? "" : " | " + extra)
                  << Color::RESET << "\n";
    }

    inline void newResult(const std::string& label, const std::string& result,
                          double timeMs, const std::string& extra = "") {
        std::cout << Color::GREEN << "    [" << std::left << std::setw(16) << label + "]"
                  << Color::RESET << result
                  << Color::DIM  << "  | " << std::fixed << std::setprecision(4)
                  << timeMs << " ms" << (extra.empty() ? "" : " | " + extra)
                  << Color::RESET << "\n";
    }

    inline void speedup(double factor, const std::string& label = "") {
        std::cout << Color::YELLOW << "    Speedup: "
                  << std::fixed << std::setprecision(1) << factor << "x faster"
                  << (label.empty() ? "" : " (" + label + ")")
                  << "\n" << Color::RESET;
    }

    inline void sectionSummary(const std::string& oldLabel, double oldMs,
                                const std::string& newLabel, double newMs,
                                int queries, double spd) {
        std::cout << Color::DIM  << "\n  ===== SCENARIO SUMMARY =====\n" << Color::RESET
                  << Color::WHITE << "  Queries run    : " << queries << "\n"
                  << Color::RED   << "  Avg " << oldLabel << ": " << std::fixed
                  << std::setprecision(4) << oldMs << " ms/query\n"
                  << Color::GREEN << "  Avg " << newLabel << ": " << std::fixed
                  << std::setprecision(4) << newMs << " ms/query\n"
                  << Color::YELLOW << "  Overall speedup: " << std::setprecision(1)
                  << spd << "x\n"
                  << Color::DIM  << "  ============================\n" << Color::RESET;
    }
}

#endif
