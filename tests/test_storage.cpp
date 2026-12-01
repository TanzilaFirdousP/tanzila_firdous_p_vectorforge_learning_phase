
#include <iostream>
#include <cassert>
#include <vector>
#include <stdexcept>

#include "VectorStore.h"

using namespace std;

int main() {

    cout << "Running VectorStore tests..." << endl;

    // TEST 1: Constructor
    cout << "\nTest 1: Constructor" << endl;

    VectorStore store(3);

    assert(store.getDimension() == 3);
    assert(store.size() == 0);

    cout << "Constructor test passed!" << endl;


    // TEST 2: Invalid dimension
    cout << "\nTest 2: Invalid dimension" << endl;

    bool exceptionCaught = false;

    try {
        VectorStore invalidStore(0);
    }
    catch (const invalid_argument&) {
        exceptionCaught = true;
    }

    assert(exceptionCaught);

    cout << "Invalid dimension test passed!" << endl;


    // TEST 3: Insert a vector
    cout << "\nTest 3: Insert" << endl;

    vector<double> values1 = {1.0, 2.0, 3.0};

    bool inserted = store.insert("A", values1);

    assert(inserted == true);
    assert(store.size() == 1);
    assert(store.contains("A") == true);

    cout << "Insert test passed!" << endl;


    // TEST 4: Retrieve a vector
    cout << "\nTest 4: Retrieve" << endl;

    vector<double> retrieved;

    bool found = store.get("A", retrieved);

    assert(found == true);
    assert(retrieved == values1);

    cout << "Retrieve test passed!" << endl;


    // TEST 5: Update an existing ID
    cout << "\nTest 5: Update existing ID" << endl;

    vector<double> updatedValues = {4.0, 5.0, 6.0};

    bool updated = store.insert("A", updatedValues);

    assert(updated == true);
    assert(store.size() == 1);

    vector<double> updatedRetrieved;

    store.get("A", updatedRetrieved);

    assert(updatedRetrieved == updatedValues);

    cout << "Update test passed!" << endl;


    // TEST 6: Invalid insertions
    cout << "\nTest 6: Invalid insertions" << endl;

    vector<double> emptyValues;

    vector<double> wrongDimension = {1.0, 2.0};

    assert(store.insert("", values1) == false);
    assert(store.insert("B", emptyValues) == false);
    assert(store.insert("B", wrongDimension) == false);

    assert(store.size() == 1);

    cout << "Invalid insertion tests passed!" << endl;


    // TEST 7: Retrieve a non-existing ID
    cout << "\nTest 7: Retrieve missing ID" << endl;

    vector<double> missingResult = {9.0, 9.0, 9.0};

    bool missingFound = store.get("XYZ", missingResult);

    assert(missingFound == false);

    // The result should remain unchanged when the ID is not found.
    assert(missingResult == vector<double>({9.0, 9.0, 9.0}));

    cout << "Missing ID retrieval test passed!" << endl;


    // TEST 8: Delete an existing ID
    cout << "\nTest 8: Delete" << endl;

    bool deleted = store.remove("A");

    assert(deleted == true);
    assert(store.size() == 0);
    assert(store.contains("A") == false);

    cout << "Delete test passed!" << endl;


    // TEST 9: Delete a non-existing ID
    cout << "\nTest 9: Delete missing ID" << endl;

    bool deletedAgain = store.remove("A");

    assert(deletedAgain == false);
    assert(store.size() == 0);

    cout << "Missing ID deletion test passed!" << endl;


    cout << "\nAll VectorStore tests passed successfully!" << endl;

    return 0;
}
