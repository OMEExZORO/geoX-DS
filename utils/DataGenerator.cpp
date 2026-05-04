#include "DataGenerator.h"
#include <fstream>
#include <sstream>
#include <random>
#include <cmath>
#include <sys/stat.h>

static bool fileExists(const std::string& path) {
    struct stat st;
    return stat(path.c_str(), &st) == 0;
}

static void makeDir(const std::string& path) {
#ifdef _WIN32
    system(("mkdir \"" + path + "\" 2>nul").c_str());
#else
    system(("mkdir -p \"" + path + "\"").c_str());
#endif
}

static const std::vector<std::string> CATEGORIES = {
    "restaurant", "hospital", "hotel", "park", "station",
    "museum", "bank", "school", "pharmacy", "mall"
};

static const std::vector<std::string> ADJECTIVES = {
    "Grand", "Royal", "Central", "City", "Green",
    "Blue", "Golden", "Silver", "Metro", "North",
    "South", "East", "West", "New", "Old"
};

static const std::vector<std::string> NOUNS = {
    "Palace", "Tower", "Garden", "Plaza", "Point",
    "Hub", "Square", "Heights", "Park", "Center",
    "Station", "House", "Court", "Gate", "Bridge"
};

static const std::vector<std::string> PLACE_PREFIXES = {
    "New ", "Old ", "North ", "South ", "East ", "West ",
    "Upper ", "Lower ", "Greater ", "Central ",
    "Al ", "Bandra ", "Koregaon ", "Viman ", "Andheri ",
    "Dadar ", "Pune ", "Mumbai ", "Delhi ", "Hyderabad ",
    "Chennai ", "Kolkata ", "Bengaluru ", "Jaipur ", "Surat "
};

static const std::vector<std::string> PLACE_SUFFIXES = {
    "Nagar", "Vihar", "Colony", "Bazaar", "Chowk",
    "Road", "Lane", "Street", "Avenue", "Market",
    "Gate", "Park", "Garden", "Heights", "Square",
    "Complex", "Township", "Sector", "Zone", "District"
};

void ensureDataExists(int numPOIs, int numRoads, int numPlaces) {
    makeDir("data");

    if (!fileExists("data/pois.csv")) {
        std::mt19937 rng(42);
        std::uniform_real_distribution<double> coord(0.0, 100.0);
        std::uniform_int_distribution<int> catIdx(0, (int)CATEGORIES.size() - 1);
        std::uniform_int_distribution<int> adjIdx(0, (int)ADJECTIVES.size() - 1);
        std::uniform_int_distribution<int> nounIdx(0, (int)NOUNS.size() - 1);

        std::ofstream f("data/pois.csv");
        for (int i = 0; i < numPOIs; ++i) {
            std::string id   = "POI_" + std::string(4 - std::to_string(i+1).size(), '0') + std::to_string(i+1);
            std::string name = ADJECTIVES[adjIdx(rng)] + " " + NOUNS[nounIdx(rng)];
            std::string cat  = CATEGORIES[catIdx(rng)];
            double x = coord(rng), y = coord(rng);
            f << id << "," << name << "," << std::fixed
              << x << "," << y << "," << cat << "\n";
        }
    }

    if (!fileExists("data/roads.csv")) {
        std::mt19937 rng(99);
        std::uniform_int_distribution<int> nodeId(0, 499);
        std::uniform_real_distribution<double> len(0.5, 20.0);
        std::uniform_int_distribution<int> traf(1, 100);

        std::ofstream f("data/roads.csv");
        for (int i = 0; i < numRoads; ++i) {
            int from = nodeId(rng), to = nodeId(rng);
            while (to == from) to = nodeId(rng);
            f << i << "," << from << "," << to << ","
              << std::fixed << len(rng) << "," << traf(rng) << "\n";
        }
    }

    if (!fileExists("data/nodes.csv")) {
        std::mt19937 rng(77);
        std::uniform_real_distribution<double> coord(0.0, 100.0);
        std::ofstream f("data/nodes.csv");
        for (int i = 0; i < 500; ++i)
            f << i << "," << std::fixed << coord(rng) << "," << coord(rng) << "\n";
    }

    if (!fileExists("data/places.csv")) {
        std::mt19937 rng(55);
        std::uniform_int_distribution<int> pIdx(0, (int)PLACE_PREFIXES.size() - 1);
        std::uniform_int_distribution<int> sIdx(0, (int)PLACE_SUFFIXES.size() - 1);

        std::ofstream f("data/places.csv");
        for (int i = 0; i < numPlaces; ++i) {
            f << PLACE_PREFIXES[pIdx(rng)] << PLACE_SUFFIXES[sIdx(rng)] << "\n";
        }
    }
}

std::vector<POI> loadPOIs(const std::string& path) {
    std::vector<POI> pois;
    std::ifstream f(path);
    std::string line;
    while (std::getline(f, line)) {
        std::istringstream ss(line);
        POI p;
        std::string xs, ys;
        std::getline(ss, p.id,       ',');
        std::getline(ss, p.name,     ',');
        std::getline(ss, xs,         ',');
        std::getline(ss, ys,         ',');
        std::getline(ss, p.category, ',');
        p.x = std::stod(xs);
        p.y = std::stod(ys);
        pois.push_back(p);
    }
    return pois;
}

std::vector<Road> loadRoads(const std::string& path) {
    std::vector<Road> roads;
    std::ifstream f(path);
    std::string line;
    while (std::getline(f, line)) {
        std::istringstream ss(line);
        Road r;
        std::string id, fr, to, len, tr;
        std::getline(ss, id,  ',');
        std::getline(ss, fr,  ',');
        std::getline(ss, to,  ',');
        std::getline(ss, len, ',');
        std::getline(ss, tr,  ',');
        r.id      = std::stoi(id);
        r.from    = std::stoi(fr);
        r.to      = std::stoi(to);
        r.length  = std::stod(len);
        r.traffic = std::stoi(tr);
        roads.push_back(r);
    }
    return roads;
}

std::vector<PlaceName> loadPlaces(const std::string& path) {
    std::vector<PlaceName> places;
    std::ifstream f(path);
    std::string line;
    while (std::getline(f, line)) {
        if (!line.empty()) places.push_back({line});
    }
    return places;
}

std::vector<Node> loadNodes(const std::string& path) {
    std::vector<Node> nodes;
    std::ifstream f(path);
    std::string line;
    while (std::getline(f, line)) {
        std::istringstream ss(line);
        Node n;
        std::string id, xs, ys;
        std::getline(ss, id, ',');
        std::getline(ss, xs, ',');
        std::getline(ss, ys, ',');
        n.id = std::stoi(id);
        n.x  = std::stod(xs);
        n.y  = std::stod(ys);
        nodes.push_back(n);
    }
    return nodes;
}
