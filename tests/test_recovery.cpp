
#include <iostream>
#include <cassert>
#include <vector>
#include <string>
#include <cmath>
#include <cstdio>

#include "VectorEngine.h"

using namespace std;

int main() {

    cout << "Running VectorEngine recovery tests..." << endl;

    const string logFilename = "test_recovery_log.txt";

    // Remove any old test log so this test starts fresh.
    remove(logFilename.c_str());


    // Store search results before destroying the engine.
    vector<SearchResult> resultsBeforeRecovery;


    // TEST 1: Insert 5 vectors and delete 2

    cout << "\nTest 1: Insert and delete vectors" << endl;

    {
        VectorEngine engine(2, logFilename);

        assert(engine.insert("A", {1.0, 0.0}));
        assert(engine.insert("B", {2.0, 0.0}));
        assert(engine.insert("C", {3.0, 0.0}));
        assert(engine.insert("D", {4.0, 0.0}));
        assert(engine.insert("E", {5.0, 0.0}));

        assert(engine.getVectorCount() == 5);

        cout << "5 vectors inserted successfully!" << endl;

        assert(engine.remove("B"));
        assert(engine.remove("D"));

        assert(engine.getVectorCount() == 3);

        cout << "2 vectors deleted successfully!" << endl;


        // Search before destroying the engine.
        vector<double> query = {0.0, 0.0};

        resultsBeforeRecovery = engine.search(query, 5, "l2");

        assert(resultsBeforeRecovery.size() == 3);

        assert(resultsBeforeRecovery[0].id == "A");
        assert(resultsBeforeRecovery[1].id == "C");
        assert(resultsBeforeRecovery[2].id == "E");

        cout << "Search results before recovery:" << endl;

        for (const SearchResult& result : resultsBeforeRecovery) {
            cout << result.id << " | Distance: "
                 << result.distance << endl;
        }

        cout << "\nDestroying the first engine..." << endl;
    }


    // The first engine has now been destroyed.
    // Its Logger destructor closes the log file.


    // TEST 2: Create a new engine and recover

    cout << "\nTest 2: Recover using the log file" << endl;

    {
        VectorEngine recoveredEngine(2, logFilename);

        cout << "New engine created!" << endl;

        recoveredEngine.recover();

        assert(recoveredEngine.getVectorCount() == 3);

        cout << "Recovery completed successfully!" << endl;
        cout << "Recovered vector count: "
             << recoveredEngine.getVectorCount() << endl;


        // Search again after recovery.
        vector<double> query = {0.0, 0.0};

        vector<SearchResult> resultsAfterRecovery =
            recoveredEngine.search(query, 5, "l2");


        // TEST 3: Compare results before and after recovery

        cout << "\nTest 3: Compare search results" << endl;

        assert(resultsAfterRecovery.size() == resultsBeforeRecovery.size());

        for (size_t i = 0; i < resultsBeforeRecovery.size(); i++) {

            assert(resultsAfterRecovery[i].id == resultsBeforeRecovery[i].id);

            assert(abs(resultsAfterRecovery[i].distance -
                       resultsBeforeRecovery[i].distance) < 1e-6);
        }

        cout << "Search results after recovery:" << endl;

        for (const SearchResult& result : resultsAfterRecovery) {
            cout << result.id << " | Distance: "
                 << result.distance << endl;
        }

        cout << "\nSearch results match perfectly!" << endl;
    }


    cout << "\nAll recovery tests passed successfully!" << endl;

    return 0;
}
