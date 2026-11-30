#include "VectorEngine.h"
#include "DistanceMetric.h"

#include <stdexcept>


// Constructor
VectorEngine::VectorEngine(std::size_t dimension,
                           const std::string& logFilename)
    : store(dimension),
      searchEngine(),
      logger(logFilename)
{
}


// Insert or update a vector
bool VectorEngine::insert(const std::string& id,
                          const std::vector<double>& values)
{
    // Validate before writing anything to the log
    if (id.empty() || values.empty() ||
        values.size() != store.getDimension()) {
        return false;
    }

    // Step 1: Log the operation
    logger.logInsert(id, values);

    // Step 2: Update memory
    return store.insert(id, values);
}


// Delete a vector
bool VectorEngine::remove(const std::string& id)
{
    // Check whether the ID exists
    if (!store.contains(id)) {
        return false;
    }

    // Step 1: Log the operation
    logger.logDelete(id);

    // Step 2: Delete from memory
    return store.remove(id);
}


// Search for the K closest vectors
std::vector<SearchResult> VectorEngine::search(
    const std::vector<double>& query,
    std::size_t k,
    const std::string& metricName
) const
{
    // Select the required distance metric
    if (metricName == "l2") {
        EuclideanMetric metric;

        return searchEngine.search(
            store, query, k, metric
        );
    }

    else if (metricName == "cosine") {
        CosineMetric metric;

        return searchEngine.search(
            store, query, k, metric
        );
    }

    else if (metricName == "dot") {
        DotProductMetric metric;

        return searchEngine.search(
            store, query, k, metric
        );
    }

    else {
        throw std::invalid_argument("Unknown distance metric");
    }
}


// Recover storage by replaying the log
void VectorEngine::recover()
{
    // Read all previously logged operations
    std::vector<LogEntry> entries = logger.readEntries();

    // Replay them in sequence
    for (const auto& entry : entries) {

        if (entry.operation == "INSERT") {

            if (!store.insert(entry.id, entry.values)) {
                throw std::runtime_error(
                    "Invalid INSERT entry during recovery"
                );
            }
        }

        else if (entry.operation == "DELETE") {
            store.remove(entry.id);
        }
    }
}


// Return number of stored vectors
std::size_t VectorEngine::getVectorCount() const
{
    return store.size();
}


// Return configured vector dimension
std::size_t VectorEngine::getDimension() const
{
    return store.getDimension();
}