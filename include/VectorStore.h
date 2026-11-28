#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <cstddef>

class VectorStore {
private:

    // Stores vector IDs and their corresponding vectors
    std::unordered_map<std::string, std::vector<double>> vectors;

    // Fixed dimension of every vector in this store
    std::size_t dimension;

public:

    // Constructor
    explicit VectorStore(std::size_t dim);

    // Insert a new vector or update an existing ID
    bool insert(const std::string& id,
                const std::vector<double>& values);

    // Delete a vector using its ID
    bool remove(const std::string& id);

    // Retrieve a vector using its ID
    bool get(const std::string& id,
             std::vector<double>& result) const;

    // Check whether an ID exists
    bool contains(const std::string& id) const;

    // Return the number of stored vectors
    std::size_t size() const;

    // Return the configured vector dimension
    std::size_t getDimension() const;

    const std::unordered_map<std::string, std::vector<double>>&
    getAllVectors() const;
};
