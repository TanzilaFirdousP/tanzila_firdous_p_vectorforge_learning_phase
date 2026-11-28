#include "SearchEngine.h"

#include "VectorStore.h"
#include "DistanceMetric.h"

#include <algorithm>
#include <stdexcept>


std::vector<SearchResult> SearchEngine::search(
    const VectorStore& store,
    const std::vector<double>& query,
    std::size_t k,
    const DistanceMetric& metric
) const
{
    if (query.empty() ||
        query.size() != store.getDimension()) {
        throw std::invalid_argument("Invalid query dimensions");
    }

    std::vector<SearchResult> results;

    const auto& storedVectors = store.getAllVectors();

    // Calculate distance from query to every stored vector
    for (const auto& entry : storedVectors) {

        double score = metric.calculate(query, entry.second);

        SearchResult result;

        result.id = entry.first;
        result.distance = score;

        results.push_back(result);
    }

    // Sort results by smallest distance first
    std::sort(results.begin(), results.end(),
        [](const SearchResult& a, const SearchResult& b) {
            return a.distance < b.distance;
        }
    );

    // Keep only the first K results
    if (results.size() > k) {
        results.resize(k);
    }

    return results;
}
