#ifndef DISPATCHER_H
#define DISPATCHER_H

#include "../core/Trie.h"
#include "../core/SuffixArray.h"
#include "../core/KDTree.h"
#include "../core/Quadtree.h"
#include "../core/SegmentTree.h"
#include "../core/FibonacciHeap.h"
#include "../core/BinaryHeap.h"
#include "../core/AVLTree.h"
#include "../core/SkipList.h"
#include "../core/UnionFind.h"
#include "../utils/DataGenerator.h"
#include <vector>
#include <string>

struct ScenarioResultA {
    int    queries;
    double avgSortedMs;
    double avgTrieMs;
    double speedup;
};

struct ScenarioResultB {
    int    queries;
    double avgLinearMs;
    double avgQTMs;
    double avgKDMs;
    double speedupKDvsLinear;
    double speedupKDvsQT;
};

struct ScenarioResultC {
    double binaryMs;
    double fibMs;
    double speedup;
    int    nodes;
    int    edges;
    double pathDist;
};

struct ScenarioResultD {
    int    insertions;
    double sortedArrayMs;
    double avlMs;
    double speedup;
};

struct ScenarioResultE {
    int    queries;
    double avgLinearMs;
    double avgSegMs;
    double speedup;
};

struct ScenarioResultF {
    int    queries;
    double avgBruteMs;
    double avgSAMs;
    double speedup;
};

class Dispatcher {
    std::vector<POI>       allPOIs;
    std::vector<Road>      allRoads;
    std::vector<PlaceName> allPlaces;
    std::vector<Node>      allNodes;

public:
    void loadData();

    ScenarioResultA runAutocomplete(int queryCount, bool verbose);
    ScenarioResultB runNearestPOI(int poiLimit, int queryCount, bool verbose);
    ScenarioResultC runRouting(int nodeLimit, bool verbose);
    ScenarioResultD runPOIRegistry(int insertCount, bool verbose);
    ScenarioResultE runRoadRangeQuery(int queryCount, bool verbose);
    ScenarioResultF runAddressMatch(int queryCount, bool verbose);

    void manualConsole();
};

#endif
