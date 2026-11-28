
#include "VectorStore.h"

#include <stdexcept>
#include <utility>

// Constructor
VectorStore::VectorStore(std::size_t dim)
    : dimension(dim)
{
    if (dim == 0) {
        throw std::invalid_argument("Dimension cannot be zero");
    }
}

// Insert or update
bool VectorStore::insert(const std::string& id,
                         const std::vector<double>& values)
{
    // Validate ID
    if (id.empty()) {
        return false;
    }

    // Validate vector
    if (values.empty() || values.size() != dimension) {
        return false;
    }

    // Insert new ID or update existing ID
    vectors[id] = values;

    return true;
}

// Delete
bool VectorStore::remove(const std::string& id)
{
    return vectors.erase(id) > 0;
}

// Retrieve
bool VectorStore::get(const std::string& id,
                      std::vector<double>& result) const
{
    auto it = vectors.find(id);

    if (it == vectors.end()) {
        return false;
    }

    result = it->second;
    return true;
}

// Check existence
bool VectorStore::contains(const std::string& id) const
{
    return vectors.find(id) != vectors.end();
}

// Number of stored vectors
std::size_t VectorStore::size() const
{
    return vectors.size();
}

// Configured dimension
std::size_t VectorStore::getDimension() const
{
    return dimension;
}

const std::unordered_map<std::string, std::vector<double>>&
VectorStore::getAllVectors() const
{
    return vectors;
}
