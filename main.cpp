
#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <limits>
#include <stdexcept>

#include "VectorEngine.h"

using namespace std;


// Read exactly 'dimension' values from the user

bool readVectorValues(size_t dimension, vector<double>& values) {

    values.clear();

    cout << "Enter " << dimension << " values:" << endl;

    for (size_t i = 0; i < dimension; i++) {

        string line;
        double value;

        cout << "Value " << i + 1 << ": ";

        getline(cin, line);

        stringstream input(line);

        char extra;

        if (!(input >> value) || (input >> extra)) {

            cout << "Invalid input. Please enter exactly one numeric value." << endl;

            return false;
        }

        values.push_back(value);
    }

    return true;
}



// Display the main menu
void displayMenu() {

    cout << "\n========== MINI-VECTORFORGE ==========" << endl;
    cout << "1. Insert / Update a vector" << endl;
    cout << "2. Delete a vector" << endl;
    cout << "3. Search for similar vectors" << endl;
    cout << "4. Show engine statistics" << endl;
    cout << "5. Exit" << endl;
    cout << "======================================" << endl;
    cout << "Enter your choice: ";
}


int main() {

    cout << "======================================" << endl;
    cout << "       Welcome to Mini-VectorForge!" << endl;
    cout << "======================================" << endl;


    // STEP 1: Get vector dimension

    long long dimensionInput;

    cout << "\nEnter the dimension of your vectors: ";

    if (!(cin >> dimensionInput) || dimensionInput <= 0) {

        cout << "Invalid dimension. Dimension must be positive." << endl;

        return 1;
    }

    size_t dimension = static_cast<size_t>(dimensionInput);

    cin.ignore(numeric_limits<streamsize>::max(), '\n');


    try {

        // STEP 2: Initialize VectorEngine

        VectorEngine engine(dimension);

        cout << "\nVectorEngine initialized successfully!" << endl;


        // STEP 3: Recover previous operations

        cout << "Checking operation log..." << endl;

        engine.recover();

        cout << "Recovery completed!" << endl;
        cout << "Restored vectors: " << engine.getVectorCount() << endl;


        // STEP 4: Start the command-line interface

        bool running = true;

        while (running) {

            displayMenu();

            int choice;

            if (!(cin >> choice)) {

                if (cin.eof()) {
                    break;
                }

                cout << "Invalid choice. Enter a number from 1 to 5." << endl;

                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                continue;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');


            switch (choice) {

                // OPTION 1: INSERT / UPDATE

                case 1: {

                    cout << "\n--- INSERT / UPDATE VECTOR ---" << endl;

                    string id;

                    cout << "Enter vector ID: ";
                    getline(cin, id);

                    // Reject empty or whitespace-only IDs
                    if (id.find_first_not_of(" \t") == string::npos) {

                        cout << "Invalid ID. Vector ID cannot be empty." << endl;
                        break;
                    }

                    vector<double> values;

                    if (!readVectorValues(dimension, values)) {
                        break;
                    }

                    try {

                        if (engine.insert(id, values)) {

                            cout << "Vector inserted / updated successfully!" << endl;
                        }
                        else {

                            cout << "Insertion failed. Check the ID and vector dimensions." << endl;
                        }
                    }
                    catch (const exception& error) {

                        cout << "Insertion error: " << error.what() << endl;
                    }

                    break;
                }



                // OPTION 2: DELETE

                case 2: {

                    cout << "\n--- DELETE VECTOR ---" << endl;

                    string id;

                    cout << "Enter vector ID to delete: ";
                    getline(cin, id);
                        
                    try {

                        if (engine.remove(id)) {

                            cout << "Vector deleted successfully!" << endl;
                        }
                        else {

                            cout << "Deletion failed. ID does not exist." << endl;
                        }
                    }
                    catch (const exception& error) {

                        cout << "Deletion error: " << error.what() << endl;
                    }

                    break;
                }


                // OPTION 3: SEARCH

                case 3: {

                    cout << "\n--- VECTOR SEARCH ---" << endl;

                    vector<double> query;

                    if (!readVectorValues(dimension, query)) {
                        break;
                    }

                    string metricName;

                    cout << "\nChoose distance metric:" << endl;
                    cout << "l2      - Euclidean distance" << endl;
                    cout << "cosine  - Cosine distance" << endl;
                    cout << "dot     - Dot product based distance" << endl;

                    cout << "Enter metric: ";
                    cin >> metricName;

                    long long kInput;

                    cout << "Enter number of results (K): ";

                    if (!(cin >> kInput) || kInput < 0) {

                        cout << "Invalid K. Enter a non-negative integer." << endl;

                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        break;
                    }

                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    try {

                        vector<SearchResult> results =
                            engine.search(query, static_cast<size_t>(kInput), metricName);

                        if (results.empty()) {

                            cout << "\nNo matching vectors found." << endl;
                        }
                        else {

                            cout << "\nTop " << results.size() << " search results:" << endl;

                            cout << "--------------------------------------" << endl;

                            for (size_t i = 0; i < results.size(); i++) {

                                cout << i + 1 << ". ID: " << results[i].id
                                     << " | Distance: " << results[i].distance
                                     << endl;
                            }

                            cout << "--------------------------------------" << endl;
                        }
                    }
                    catch (const invalid_argument& error) {

                        cout << "Search error: " << error.what() << endl;
                    }

                    break;
                }


                // OPTION 4: STATISTICS

                case 4: {

                    cout << "\n--- ENGINE STATISTICS ---" << endl;

                    cout << "Vector dimension: "
                         << engine.getDimension() << endl;

                    cout << "Stored vectors: "
                         << engine.getVectorCount() << endl;

                    break;
                }


                // OPTION 5: EXIT

                case 5: {

                    cout << "\nShutting down Mini-VectorForge..." << endl;

                    running = false;

                    break;
                }


                // INVALID MENU OPTION

                default: {

                    cout << "Invalid choice. Please select an option from 1 to 5." << endl;

                }
            }
        }

        cout << "\nThank you for using Mini-VectorForge!" << endl;

    }
    catch (const exception& error) {

        cout << "\nApplication error: " << error.what() << endl;

        return 1;
    }


    return 0;
}
