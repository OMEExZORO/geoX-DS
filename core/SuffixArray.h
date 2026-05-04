#ifndef SUFFIXARRAY_H
#define SUFFIXARRAY_H

#include <string>
#include <vector>

struct SAMatch {
    int         position;
    std::string context;
};

class SuffixArray {
    std::string        text_;
    std::vector<int>   sa_;
    std::vector<int>   rank_;
    std::vector<int>   lcp_;
    int                buildComparisons_ = 0;

    void buildSA();
    void buildLCP();

public:
    void build(const std::string& corpus);

    std::vector<SAMatch> search(const std::string& pattern, int limit = 10) const;
    int  size()              const { return (int)sa_.size(); }
    int  getBuildComparisons() const { return buildComparisons_; }
};

#endif
