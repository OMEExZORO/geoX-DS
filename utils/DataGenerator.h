#ifndef DATA_GENERATOR_H
#define DATA_GENERATOR_H

#include <string>
#include <vector>

// ── Shared structs used across all scenarios ──────────────────────────────

struct POI {
    std::string id;       // "POI_0001"
    std::string name;     // e.g. "Hotel Galaxy"
    double      x, y;    // coordinates in 100×100 grid
    std::string category; // "restaurant", "hospital", "hotel", "park", "station"
};

struct Road {
    int    id;
    int    from, to;      // node IDs (0–499)
    double length;        // edge weight
    int    traffic;       // 1–100 (traffic intensity)
};

struct PlaceName {
    std::string name;     // for autocomplete / suffix array queries
};

// ── Node coordinates for the road graph ─────────────────────────────────
struct Node {
    int    id;
    double x, y;
};

// ── Generator & loader ────────────────────────────────────────────────────
void ensureDataExists(int numPOIs, int numRoads, int numPlaces);

std::vector<POI>       loadPOIs(const std::string& path);
std::vector<Road>      loadRoads(const std::string& path);
std::vector<PlaceName> loadPlaces(const std::string& path);
std::vector<Node>      loadNodes(const std::string& path);

#endif
