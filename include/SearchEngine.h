#pragma once

#include <string>
#include <vector>
#include <cstddef>

class VectorStore;
class DistanceMetric;


// Represents one search result
struct SearchResult {
    std::string id;
    double distance;
};


class SearchEngine {
public:
    std::vector<SearchResult> search(
        const VectorStore& store,
        const std::vector<double>& query,
        std::size_t k,
        const DistanceMetric& metric
    ) const;
};
