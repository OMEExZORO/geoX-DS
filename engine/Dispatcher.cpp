#include "Dispatcher.h"
#include "../utils/Timer.h"
#include "../utils/Printer.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <random>
#include <sstream>
#include <cmath>
#include <climits>
#include <vector>

void Dispatcher::loadData() {
    ensureDataExists(5000, 3000, 500);
    allPOIs   = loadPOIs("data/pois.csv");
    allRoads  = loadRoads("data/roads.csv");
    allPlaces = loadPlaces("data/places.csv");
    allNodes  = loadNodes("data/nodes.csv");
    Printer::success("Loaded " + std::to_string(allPOIs.size()) + " POIs, "
                   + std::to_string(allRoads.size()) + " roads, "
                   + std::to_string(allPlaces.size()) + " place names.");
    std::cout << std::flush;
}

ScenarioResultA Dispatcher::runAutocomplete(int queryCount, bool verbose) {
    std::vector<std::string> names;
    for (const auto& p : allPlaces) names.push_back(p.name);

    Trie trie;
    for (const auto& n : names) trie.insert(n);

    std::sort(names.begin(), names.end());

    std::vector<std::string> queries;
    for (int i = 0; i < queryCount && i < (int)names.size(); ++i)
        queries.push_back(names[i].substr(0, std::min(3, (int)names[i].size())));

    if (verbose) {
        Printer::info("Trie  : " + std::to_string(trie.getWordCount()) + " words, "
                    + std::to_string(trie.getNodeCount()) + " nodes");
        Printer::info("Sorted Array: " + std::to_string(names.size()) + " entries");
    }

    Timer timer;
    double totalSorted = 0, totalTrie = 0;

    for (int q = 0; q < (int)queries.size(); ++q) {
        const std::string& prefix = queries[q];

        timer.start();
        std::vector<std::string> sortedRes;
        auto it = std::lower_bound(names.begin(), names.end(), prefix);
        while (it != names.end() && it->substr(0, prefix.size()) == prefix) {
            sortedRes.push_back(*it++);
            if ((int)sortedRes.size() >= 5) break;
        }
        timer.stop();
        double sortedMs = timer.elapsedMilliseconds();
        totalSorted += sortedMs;

        timer.start();
        auto trieRes = trie.prefixSearch(prefix, 5);
        timer.stop();
        double trieMs = timer.elapsedMilliseconds();
        totalTrie += trieMs;

        if (verbose && q < 5) {
            std::cout << Color::WHITE << "\n  Query \"" << prefix << "\":\n" << Color::RESET;
            Printer::oldResult("Sorted Array", std::to_string(sortedRes.size()) + " matches", sortedMs, "binary search + scan");
            Printer::newResult("Trie",         std::to_string(trieRes.size())   + " matches", trieMs,   "prefix traversal O(m)");
            if (!trieRes.empty())
                std::cout << Color::DIM << "    Top match: " << trieRes[0] << "\n" << Color::RESET;
        }
    }

    double avgS  = totalSorted / queryCount;
    double avgT  = totalTrie   / queryCount;
    double spd   = (avgT > 0) ? avgS / avgT : 1.0;

    if (verbose) Printer::sectionSummary("Sorted Array", avgS, "Trie", avgT, queryCount, spd);
    return { queryCount, avgS, avgT, spd };
}

ScenarioResultB Dispatcher::runNearestPOI(int poiLimit, int queryCount, bool verbose) {
    std::vector<POI> subset(allPOIs.begin(),
                            allPOIs.begin() + std::min(poiLimit, (int)allPOIs.size()));

    Quadtree qt(50.0, 50.0, 50.0, 50.0);
    std::vector<KDPoint> pts;
    for (int i = 0; i < (int)subset.size(); ++i) {
        qt.insert({ subset[i].x, subset[i].y, subset[i].id, subset[i].name });
        pts.push_back({ subset[i].x, subset[i].y, subset[i].id, subset[i].name, i });
    }

    KDTree kdTree;
    auto ptsCopy = pts;
    kdTree.build(ptsCopy);

    if (verbose) {
        Printer::info("KD-Tree : " + std::to_string(kdTree.getNodeCount())
                    + " nodes, depth " + std::to_string(kdTree.getDepth())
                    + ", build " + std::to_string(kdTree.getBuildTimeMs()).substr(0, 5) + " ms");
        Printer::info("Quadtree: " + std::to_string(qt.getNodeCount()) + " quad cells");
    }

    std::mt19937 rng(777);
    std::uniform_real_distribution<double> coord(0.0, 100.0);
    Timer timer;
    double totLinear = 0, totQT = 0, totKD = 0;

    for (int q = 1; q <= queryCount; ++q) {
        double qx = coord(rng), qy = coord(rng);

        timer.start();
        double bestD = 1e18; int bestI = 0;
        for (int i = 0; i < (int)subset.size(); ++i) {
            double d = std::sqrt((subset[i].x-qx)*(subset[i].x-qx)
                               + (subset[i].y-qy)*(subset[i].y-qy));
            if (d < bestD) { bestD = d; bestI = i; }
        }
        timer.stop();
        double linearMs = timer.elapsedMilliseconds();
        totLinear += linearMs;

        timer.start();
        auto qtRes = qt.nearest(qx, qy);
        timer.stop();
        double qtMs = timer.elapsedMilliseconds();
        totQT += qtMs;

        timer.start();
        auto kdRes = kdTree.nearestNeighbour(qx, qy);
        timer.stop();
        double kdMs = timer.elapsedMilliseconds();
        totKD += kdMs;

        if (verbose && (q <= 5 || q == queryCount)) {
            std::cout << Color::WHITE << "\n  Query #" << q
                      << " | Location (" << std::fixed << std::setprecision(2)
                      << qx << ", " << qy << ")\n" << Color::RESET;
            Printer::oldResult("Linear Scan", subset[bestI].name + " d=" + std::to_string(bestD).substr(0,5), linearMs,
                               std::to_string((int)subset.size()) + " comparisons");
            Printer::oldResult("Quadtree",    qtRes.point.poiName + " d=" + std::to_string(qtRes.distance).substr(0,5), qtMs,
                               std::to_string(qtRes.cellsChecked) + " cells");
            Printer::newResult("KD-Tree",     kdRes.point.poiName + " d=" + std::to_string(kdRes.distance).substr(0,5), kdMs,
                               std::to_string(kdRes.nodesVisited) + " nodes");
            if (q == 5 && queryCount > 6)
                std::cout << Color::DIM << "    ... (" << queryCount-6 << " more running) ...\n" << Color::RESET;
        }
    }

    double avgL = totLinear / queryCount;
    double avgQ = totQT     / queryCount;
    double avgK = totKD     / queryCount;
    double spdKL = (avgK > 0) ? avgL / avgK : 1.0;
    double spdKQ = (avgK > 0) ? avgQ / avgK : 1.0;

    if (verbose) {
        std::cout << Color::DIM << "\n  ===== SCENARIO SUMMARY =====\n" << Color::RESET
                  << Color::WHITE  << "  Queries        : " << queryCount << "\n"
                  << Color::RED    << "  Avg Linear     : " << std::fixed << std::setprecision(4) << avgL << " ms\n"
                  << Color::RED    << "  Avg Quadtree   : " << avgQ << " ms\n"
                  << Color::GREEN  << "  Avg KD-Tree    : " << avgK << " ms\n"
                  << Color::YELLOW << "  KD vs Linear   : " << std::setprecision(1) << spdKL << "x faster\n"
                  << Color::YELLOW << "  KD vs Quadtree : " << spdKQ << "x faster\n"
                  << Color::DIM    << "  ============================\n" << Color::RESET;
    }
    return { queryCount, avgL, avgQ, avgK, spdKL, spdKQ };
}

static double dijkstraBinaryHeap(const std::vector<std::vector<std::pair<int,double>>>& adj,
                                  int src, int dst, int n, int& extracts) {
    std::vector<double> dist(n, 1e18);
    dist[src] = 0;
    BinaryHeap heap;
    heap.push(src, 0);
    while (!heap.empty()) {
        auto [u, d] = heap.popMin();
        if (d > dist[u]) continue;
        if (u == dst) break;
        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                heap.push(v, dist[v]);
            }
        }
    }
    extracts = heap.getExtracts();
    return dist[dst];
}

static double dijkstraFibHeap(const std::vector<std::vector<std::pair<int,double>>>& adj,
                               int src, int dst, int n, int& extracts) {
    std::vector<double> dist(n, 1e18);
    std::vector<FibNode*> nodes(n, nullptr);
    dist[src] = 0;
    FibonacciHeap fh;
    for (int i = 0; i < n; ++i)
        nodes[i] = fh.insert(i, (i == src) ? 0.0 : 1e18);

    while (!fh.empty()) {
        auto [u, d] = fh.extractMin();
        if (u == dst) break;
        if (d > dist[u] + 1e-9) continue;
        for (auto [v, w] : adj[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                fh.decreaseKey(nodes[v], dist[v]);
            }
        }
    }
    extracts = fh.getExtracts();
    return dist[dst];
}

ScenarioResultC Dispatcher::runRouting(int nodeLimit, bool verbose) {
    int n = std::min(nodeLimit, (int)allNodes.size());
    std::vector<std::vector<std::pair<int,double>>> adj(n);
    int edgeCount = 0;
    for (const auto& r : allRoads) {
        if (r.from < n && r.to < n) {
            adj[r.from].push_back({r.to,   r.length});
            adj[r.to  ].push_back({r.from, r.length});
            ++edgeCount;
        }
    }

    int src = 0, dst = n - 1;
    Timer timer;
    int extB = 0, extF = 0;

    timer.start();
    double distB = dijkstraBinaryHeap(adj, src, dst, n, extB);
    timer.stop();
    double bMs = timer.elapsedMilliseconds();

    timer.start();
    double distF = dijkstraFibHeap(adj, src, dst, n, extF);
    timer.stop();
    double fMs = timer.elapsedMilliseconds();

    double spd = (fMs > 0) ? bMs / fMs : 1.0;

    if (verbose) {
        Printer::divider("ROUTING — Binary Heap vs Fibonacci Heap (Dijkstra)");
        std::cout << Color::WHITE << "  Graph: " << n << " nodes, " << edgeCount << " edges\n"
                  << "  Source: Node " << src << " → Destination: Node " << dst << "\n\n";
        Printer::oldResult("Binary Heap",    "dist=" + std::to_string(distB).substr(0,6) + " | extracts=" + std::to_string(extB), bMs);
        Printer::newResult("Fibonacci Heap", "dist=" + std::to_string(distF).substr(0,6) + " | extracts=" + std::to_string(extF), fMs);
        Printer::speedup(spd, "Fibonacci Heap O(E + V log V) vs Binary Heap O((V+E) log V)");
    }
    return { bMs, fMs, spd, n, edgeCount, distB };
}

ScenarioResultD Dispatcher::runPOIRegistry(int insertCount, bool verbose) {
    int limit = std::min(insertCount, (int)allPOIs.size());
    std::vector<POI> subset(allPOIs.begin(), allPOIs.begin() + limit);

    Timer timer;

    timer.start();
    std::vector<POI> sortedArr;
    sortedArr.reserve(limit);
    for (const auto& p : subset) {
        auto it = std::lower_bound(sortedArr.begin(), sortedArr.end(), p,
                                   [](const POI& a, const POI& b){ return a.id < b.id; });
        sortedArr.insert(it, p);
    }
    timer.stop();
    double sortedMs = timer.elapsedMilliseconds();

    timer.start();
    AVLTree avl;
    for (const auto& p : subset) avl.insert(p);
    timer.stop();
    double avlMs = timer.elapsedMilliseconds();

    double spd = (avlMs > 0) ? sortedMs / avlMs : 1.0;

    if (verbose) {
        Printer::divider("POI REGISTRY — Sorted Array vs AVL Tree (Dynamic Insertions)");
        std::cout << Color::WHITE << "  Inserting " << limit << " POIs dynamically:\n\n";
        Printer::oldResult("Sorted Array", "O(n) per insert (shift + maintain order)", sortedMs);
        Printer::newResult("AVL Tree",     "O(log n) per insert, depth=" + std::to_string(avl.getNodeCount()), avlMs);
        Printer::speedup(spd, "AVL balanced rotations eliminate O(n) shifts");
    }
    return { limit, sortedMs, avlMs, spd };
}

ScenarioResultE Dispatcher::runRoadRangeQuery(int queryCount, bool verbose) {
    std::vector<RoadSegment> segs;
    for (const auto& r : allRoads)
        segs.push_back({ r.id, r.from, r.to, r.length, r.traffic });

    SegmentTree st;
    st.build(segs);

    std::mt19937 rng(42);
    std::uniform_int_distribution<int> rangeD(0, (int)segs.size() - 1);
    Timer timer;
    double totLinear = 0, totSeg = 0;

    for (int q = 1; q <= queryCount; ++q) {
        int l = rangeD(rng), r = rangeD(rng);
        if (l > r) std::swap(l, r);

        timer.start();
        int maxTrLinear = INT_MIN;
        for (int i = l; i <= r; ++i) maxTrLinear = std::max(maxTrLinear, segs[i].traffic);
        timer.stop();
        double linearMs = timer.elapsedMilliseconds();
        totLinear += linearMs;

        timer.start();
        auto res = st.query(l, r);
        timer.stop();
        double segMs = timer.elapsedMilliseconds();
        totSeg += segMs;

        if (verbose && (q <= 5 || q == queryCount)) {
            std::cout << Color::WHITE << "\n  Range Query #" << q
                      << " | Segments [" << l << ", " << r << "]:\n" << Color::RESET;
            Printer::oldResult("Linear Scan",   "maxTraffic=" + std::to_string(maxTrLinear), linearMs,
                               std::to_string(r-l+1) + " elements scanned");
            Printer::newResult("Segment Tree",  "maxTraffic=" + std::to_string(res.maxTraffic), segMs,
                               "O(log n) nodes");
            if (q == 5 && queryCount > 6)
                std::cout << Color::DIM << "    ... (" << queryCount-6 << " more) ...\n" << Color::RESET;
        }
    }

    double avgL = totLinear / queryCount;
    double avgS = totSeg    / queryCount;
    double spd  = (avgS > 0) ? avgL / avgS : 1.0;
    if (verbose) Printer::sectionSummary("Linear Scan", avgL, "Segment Tree", avgS, queryCount, spd);
    return { queryCount, avgL, avgS, spd };
}

ScenarioResultF Dispatcher::runAddressMatch(int queryCount, bool verbose) {
    std::string corpus;
    for (const auto& p : allPlaces) corpus += p.name + "\n";

    SuffixArray sa;
    sa.build(corpus);

    std::vector<std::string> patterns;
    std::mt19937 rng(99);
    for (const auto& p : allPlaces) {
        if ((int)patterns.size() >= queryCount) break;
        if (p.name.size() >= 4)
            patterns.push_back(p.name.substr(0, 4));
    }
    while ((int)patterns.size() < queryCount) patterns.push_back("New");

    Timer timer;
    double totBrute = 0, totSA = 0;

    for (int q = 0; q < (int)patterns.size(); ++q) {
        const std::string& pat = patterns[q];

        timer.start();
        int bruteCount = 0;
        for (const auto& p : allPlaces)
            if (p.name.find(pat) != std::string::npos) ++bruteCount;
        timer.stop();
        double bruteMs = timer.elapsedMilliseconds();
        totBrute += bruteMs;

        timer.start();
        auto saRes = sa.search(pat, 5);
        timer.stop();
        double saMs = timer.elapsedMilliseconds();
        totSA += saMs;

        if (verbose && (q < 5 || q == queryCount - 1)) {
            std::cout << Color::WHITE << "\n  Pattern \"" << pat << "\":\n" << Color::RESET;
            Printer::oldResult("Brute Force",  std::to_string(bruteCount) + " matches, O(n*m)", bruteMs);
            Printer::newResult("Suffix Array", std::to_string(saRes.size()) + " matches, O(m log n)", saMs);
            if (q == 4 && queryCount > 6)
                std::cout << Color::DIM << "    ... (" << queryCount-6 << " more) ...\n" << Color::RESET;
        }
    }

    double avgB = totBrute / queryCount;
    double avgS = totSA    / queryCount;
    double spd  = (avgS > 0) ? avgB / avgS : 1.0;
    if (verbose) Printer::sectionSummary("Brute Force", avgB, "Suffix Array", avgS, queryCount, spd);
    return { queryCount, avgB, avgS, spd };
}

void Dispatcher::manualConsole() {
    Trie trie;
    for (const auto& p : allPlaces) trie.insert(p.name);

    std::vector<KDPoint> pts;
    for (int i = 0; i < (int)allPOIs.size(); ++i)
        pts.push_back({ allPOIs[i].x, allPOIs[i].y, allPOIs[i].id, allPOIs[i].name, i });
    KDTree kdTree;
    auto ptsCopy = pts;
    kdTree.build(ptsCopy);

    UnionFind uf((int)allNodes.size());
    int merged = 0;
    for (const auto& r : allRoads) {
        if (r.from < (int)allNodes.size() && r.to < (int)allNodes.size())
            if (uf.unite(r.from, r.to)) ++merged;
    }

    SkipList sl;
    std::mt19937 rng(11);
    std::uniform_real_distribution<double> coord(0.0, 100.0);
    double cx = coord(rng), cy = coord(rng);
    for (const auto& p : allPOIs) {
        double d = std::sqrt((p.x-cx)*(p.x-cx) + (p.y-cy)*(p.y-cy));
        sl.insert(d, p.id, p.name);
    }

    Printer::info("KD-Tree: " + std::to_string(kdTree.getNodeCount()) + " nodes | "
                + "Trie: " + std::to_string(trie.getWordCount()) + " words | "
                + "Zone clusters: " + std::to_string(uf.components()));

    std::cout << Color::DIM
              << "  Commands: SEARCH <prefix> | NEAREST <x> <y> | ZONE <n1> <n2> | TOPK <k> | STATS | EXIT\n"
              << Color::RESET;

    std::string line;
    while (true) {
        std::cout << Color::CYAN << "\n  GeoX Console> " << Color::RESET;
        if (!std::getline(std::cin, line)) break;

        std::istringstream iss(line);
        std::string cmd; iss >> cmd;
        for (auto& c : cmd) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));

        if (cmd == "EXIT") {
            Printer::info("Returning to main menu...");
            break;

        } else if (cmd == "SEARCH") {
            std::string prefix; iss >> prefix;
            auto res = trie.prefixSearch(prefix, 8);
            if (res.empty()) { Printer::warn("No matches for \"" + prefix + "\""); continue; }
            std::cout << Color::GREEN << "  Autocomplete for \"" << prefix << "\" (" << res.size() << " matches):\n";
            for (int i = 0; i < (int)res.size(); ++i)
                std::cout << "    " << (i+1) << ". " << res[i] << "\n";
            std::cout << Color::RESET;

        } else if (cmd == "NEAREST") {
            double x, y;
            if (!(iss >> x >> y)) { Printer::error("Usage: NEAREST <x> <y>"); continue; }
            auto res = kdTree.nearestNeighbour(x, y);
            std::cout << Color::GREEN
                      << "  Nearest POI to (" << std::fixed << std::setprecision(2) << x << ", " << y << "):\n"
                      << "  " << res.point.poiName << " [" << res.point.poiId << "]"
                      << " | dist: " << std::setprecision(3) << res.distance
                      << " | nodes visited: " << res.nodesVisited << "\n"
                      << Color::RESET;

        } else if (cmd == "ZONE") {
            int n1, n2;
            if (!(iss >> n1 >> n2)) { Printer::error("Usage: ZONE <node1> <node2>"); continue; }
            if (n1 < 0 || n2 < 0 || n1 >= uf.size() || n2 >= uf.size()) {
                Printer::error("Node IDs must be in [0, " + std::to_string(uf.size()-1) + "]");
                continue;
            }
            bool conn = uf.connected(n1, n2);
            std::cout << (conn ? Color::GREEN : Color::RED)
                      << "  Nodes " << n1 << " and " << n2 << " are "
                      << (conn ? "CONNECTED" : "NOT CONNECTED") << " (same road zone)\n"
                      << Color::RESET;

        } else if (cmd == "TOPK") {
            int k; if (!(iss >> k)) k = 5;
            auto topK = sl.topK(k);
            std::cout << Color::GREEN << "  Top " << k << " nearest POIs (Skip List):\n";
            for (int i = 0; i < (int)topK.size(); ++i)
                std::cout << "    " << (i+1) << ". " << topK[i].second
                          << " | dist: " << std::fixed << std::setprecision(3) << topK[i].first << "\n";
            std::cout << Color::RESET;

        } else if (cmd == "STATS") {
            std::cout << Color::YELLOW
                      << "  KD-Tree nodes     : " << kdTree.getNodeCount() << "\n"
                      << "  KD-Tree depth     : " << kdTree.getDepth() << "\n"
                      << "  Trie words        : " << trie.getWordCount() << "\n"
                      << "  Trie nodes        : " << trie.getNodeCount() << "\n"
                      << "  Road zone clusters: " << uf.components() << "\n"
                      << "  Skip List size    : " << sl.size() << " | levels: " << sl.level() << "\n"
                      << Color::RESET;

        } else {
            Printer::error("Unknown command: " + cmd);
        }
    }
}
