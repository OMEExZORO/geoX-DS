#include "SuffixArray.h"
#include <algorithm>
#include <climits>

void SuffixArray::buildSA() {
    int n = (int)text_.size();
    sa_.resize(n);
    rank_.resize(n);
    std::vector<int> tmp(n);

    for (int i = 0; i < n; ++i) { sa_[i] = i; rank_[i] = text_[i]; }

    for (int gap = 1; gap < n; gap <<= 1) {
        auto cmp = [&](int a, int b) {
            ++buildComparisons_;
            if (rank_[a] != rank_[b]) return rank_[a] < rank_[b];
            int ra = a + gap < n ? rank_[a + gap] : -1;
            int rb = b + gap < n ? rank_[b + gap] : -1;
            return ra < rb;
        };
        std::sort(sa_.begin(), sa_.end(), cmp);
        tmp[sa_[0]] = 0;
        for (int i = 1; i < n; ++i)
            tmp[sa_[i]] = tmp[sa_[i-1]] + (cmp(sa_[i-1], sa_[i]) ? 1 : 0);
        rank_ = tmp;
        if (rank_[sa_[n-1]] == n - 1) break;
    }
}

void SuffixArray::buildLCP() {
    int n = (int)text_.size();
    lcp_.resize(n, 0);
    std::vector<int> inv(n);
    for (int i = 0; i < n; ++i) inv[sa_[i]] = i;
    int h = 0;
    for (int i = 0; i < n; ++i) {
        if (inv[i] > 0) {
            int j = sa_[inv[i] - 1];
            while (i + h < n && j + h < n && text_[i+h] == text_[j+h]) ++h;
            lcp_[inv[i]] = h;
            if (h > 0) --h;
        }
    }
}

void SuffixArray::build(const std::string& corpus) {
    text_ = corpus;
    buildSA();
    buildLCP();
}

std::vector<SAMatch> SuffixArray::search(const std::string& pattern, int limit) const {
    int n   = (int)text_.size();
    int m   = (int)pattern.size();

    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (text_.substr(sa_[mid], m) < pattern) lo = mid + 1;
        else hi = mid;
    }
    int start = lo;
    hi = n;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        std::string sub = text_.substr(sa_[mid], std::min(m, n - sa_[mid]));
        if (sub.substr(0, m) <= pattern && sub != text_.substr(sa_[mid], m).substr(0, m))
            lo = mid + 1;
        else if (sub < pattern) lo = mid + 1;
        else hi = mid;
    }

    lo = start; hi = n;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        std::string sub = text_.substr(sa_[mid], std::min(m, n - sa_[mid]));
        if (sub.substr(0, std::min((int)sub.size(), m)) == pattern) lo = mid + 1;
        else hi = mid;
    }
    int end = lo;

    std::vector<SAMatch> results;
    for (int i = start; i < end && (int)results.size() < limit; ++i) {
        int pos = sa_[i];
        int ctxStart = std::max(0, pos - 5);
        int ctxEnd   = std::min(n, pos + m + 15);
        results.push_back({ pos, text_.substr(ctxStart, ctxEnd - ctxStart) });
    }
    return results;
}
