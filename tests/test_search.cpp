
#include <iostream>
#include <cassert>
#include <vector>
#include <stdexcept>

#include "VectorStore.h"
#include "SearchEngine.h"
#include "DistanceMetric.h"

using namespace std;

int main() {

    cout << "Running SearchEngine tests..." << endl;

    VectorStore store(2);
    SearchEngine searchEngine;

    EuclideanMetric euclidean;
    DotProductMetric dotProduct;


    // TEST 1: Insert 25 vectors

    cout << "\nTest 1: Insert 25 vectors" << endl;

    for (int i = 1; i <= 25; i++) {

        vector<double> values = {
            static_cast<double>(i), 0.0
        };

        string id = "V" + to_string(i);

        assert(store.insert(id, values));
    }

    assert(store.size() == 25);

    cout << "25 vectors inserted successfully!" << endl;


    // TEST 2: Top-3 search

    cout << "\nTest 2: Top-3 search" << endl;

    vector<double> query = {0.0, 0.0};

    vector<SearchResult> results =
        searchEngine.search(store, query, 3, euclidean);

    assert(results.size() == 3);

    assert(results[0].id == "V1");
    assert(results[1].id == "V2");
    assert(results[2].id == "V3");

    cout << "Top-3 results:" << endl;

    for (const SearchResult& result : results) {
        cout << result.id << " | Distance: "
             << result.distance << endl;
    }


    // TEST 3: Top-5 search

    cout << "\nTest 3: Top-5 search" << endl;

    results = searchEngine.search(store, query, 5, euclidean);

    assert(results.size() == 5);

    for (int i = 0; i < 5; i++) {
        assert(results[i].id == "V" + to_string(i + 1));
    }

    cout << "Top-5 results:" << endl;

    for (const SearchResult& result : results) {
        cout << result.id << " | Distance: "
             << result.distance << endl;
    }


    // TEST 4: Generic distance metric

    cout << "\nTest 4: Dot product search" << endl;

    vector<double> dotQuery = {1.0, 0.0};

    results = searchEngine.search(store, dotQuery, 3, dotProduct);

    assert(results.size() == 3);

    assert(results[0].id == "V25");
    assert(results[1].id == "V24");
    assert(results[2].id == "V23");

    cout << "Dot product search passed!" << endl;


    // TEST 5: k = 0

    cout << "\nTest 5: k = 0" << endl;

    results = searchEngine.search(store, query, 0, euclidean);

    assert(results.empty());

    cout << "k = 0 handled correctly!" << endl;


    // TEST 6: k larger than number of vectors

    cout << "\nTest 6: k larger than storage size" << endl;

    results = searchEngine.search(store, query, 30, euclidean);

    assert(results.size() == 25);

    cout << "Returned all " << results.size()
         << " available vectors!" << endl;


    // TEST 7: Search an empty store

    cout << "\nTest 7: Empty store search" << endl;

    VectorStore emptyStore(2);

    results = searchEngine.search(emptyStore, query, 5, euclidean);

    assert(results.empty());

    cout << "Empty store handled correctly!" << endl;


    // TEST 8: Mismatched query dimensions

    cout << "\nTest 8: Mismatched dimensions" << endl;

    vector<double> wrongQuery = {1.0, 2.0, 3.0};

    bool exceptionCaught = false;

    try {
        searchEngine.search(store, wrongQuery, 3, euclidean);
    }
    catch (const invalid_argument&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    cout << "Mismatched dimensions rejected correctly!" << endl;


    // TEST 9: Updating a vector changes search results

    cout << "\nTest 9: Update and search" << endl;

    vector<double> updatedValues = {30.0, 0.0};

    assert(store.insert("V1", updatedValues));

    results = searchEngine.search(store, query, 3, euclidean);

    assert(results[0].id == "V2");
    assert(results[1].id == "V3");
    assert(results[2].id == "V4");

    cout << "Search reflects updated vector values!" << endl;


    // TEST 10: Deleting a vector changes search results

    cout << "\nTest 10: Delete and search" << endl;

    assert(store.remove("V2"));

    results = searchEngine.search(store, query, 3, euclidean);

    assert(results[0].id == "V3");
    assert(results[1].id == "V4");
    assert(results[2].id == "V5");

    cout << "Search reflects deleted vectors!" << endl;


    // TEST 11: Delete a nonexistent ID

    cout << "\nTest 11: Delete nonexistent ID" << endl;

    assert(store.remove("V100") == false);

    cout << "Nonexistent ID deletion handled correctly!" << endl;


    cout << "\nAll SearchEngine tests passed successfully!" << endl;

    return 0;
}
