#pragma once

#include <string>
#include <vector>
#include <cstddef>

#include "VectorStore.h"
#include "SearchEngine.h"
#include "Logger.h"

class VectorEngine {
private:
    // Components owned by VectorEngine
    VectorStore store;
    SearchEngine searchEngine;
    Logger logger;

public:
    // Constructor
    VectorEngine(std::size_t dimension,
                 const std::string& logFilename = "operations.txt");

    // Insert or update a vector
    bool insert(const std::string& id,
                const std::vector<double>& values);

    // Delete a vector
    bool remove(const std::string& id);

    // Search for the K closest vectors
    std::vector<SearchResult> search(
        const std::vector<double>& query,
        std::size_t k,
        const std::string& metricName
    ) const;

    // Rebuild storage using the operation log
    void recover();

    // Useful information about the engine
    std::size_t getVectorCount() const;

    std::size_t getDimension() const;
};