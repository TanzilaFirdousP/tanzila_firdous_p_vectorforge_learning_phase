# Mini-VectorForge

Mini-VectorForge is a C++ based vector storage and similarity-search engine that allows users to store, update, delete and search numerical vectors using different distance metrics.

The project focuses on implementing the core functionality of a basic vector search system from scratch, using OOP concepts, file handling, and modular C++ programming.

---

## Getting Started

Follow these steps to clone and run the project on your system.

### Prerequisites

- A C++ compiler supporting C++17
- CMake (version 3.16 or above)
- Git

### 1. Clone the repository

```bash
git clone https://github.com/TanzilaFirdousP/tanzila_firdous_p_vectorforge_learning_phase.git
cd tanzila_firdous_p_vectorforge_learning_phase
```

### 2. Configure the project

For MinGW users:

```bash
cmake -S . -B build -G "MinGW Makefiles"
```

### 3. Build the project

```bash
cmake --build build
```

### 4. Run the application

```bash
./build/VectorForge.exe
```

The application will ask for the vector dimension before displaying the main menu.

---

## Explanation

Mini-VectorForge provides an interactive command-line interface through which the user can perform different operations on stored vectors.

### Application Preview

Here is the command-line interface of Mini-VectorForge:

![Mini-VectorForge CLI Menu](screenshots/CLI-screenshot.png)

### Features

The application provides five options:

**1. Insert / Update a Vector**

Allows the user to insert a new vector by assigning it a unique ID. If the entered ID already exists, its values are updated instead of creating another entry.

Every successful insertion or update is recorded in the log file.

**2. Delete a Vector**

Allows the user to delete a vector using its ID. The operation is recorded in the log file so that the deletion is also reflected during recovery.

The application also handles cases where the entered ID does not exist.

**3. Search for Similar Vectors**

This is the main functionality of the project. The user enters a query vector, selects a distance metric, and specifies the number of results (`k`) they want.

The search engine calculates the distance between the query and every stored vector, sorts the results, and returns the top-k matches.

The available metrics are:

- **L2:** Euclidean distance
- **Cosine:** Cosine distance
- **Dot:** Negative dot product

The results are displayed in ascending order of distance. A smaller distance represents a better match.

**4. Show Engine Statistics**

Displays basic information about the current engine, including the number of vectors stored and the dimension of each vector.

**5. Exit**

Closes the application. The operations recorded in the log file can be used to reconstruct the stored vectors when the application is started again.

---

## Module-wise Explanation

The project is divided into five main modules. Each module has a header (`.h`) file containing its declarations and a source (`.cpp`) file containing the corresponding implementations.

### 1. VectorStore

**Files:** `VectorStore.h` and `VectorStore.cpp`

This module handles the actual storage of vectors.

The vectors are stored using an `unordered_map`, where each vector ID is mapped to its corresponding numerical values.

```cpp
std::unordered_map<std::string, std::vector<double>> vectors;
```

The main functions include:

- `insert()` – Inserts a new vector or updates an existing one.
- `remove()` – Deletes a vector using its ID.
- `get()` – Retrieves a vector using its ID.
- `contains()` – Checks whether an ID exists.
- `size()` – Returns the number of vectors currently stored.
- `getDimension()` – Returns the dimension of the vectors.

The module also checks that inserted vectors have the correct dimension and that their IDs and values are valid.

Keeping storage separate from searching makes it easier to manage the stored data without mixing it with the search implementation.

### 2. DistanceMetric

**Files:** `DistanceMetric.h` and `DistanceMetric.cpp`

This module is responsible for calculating the distance or similarity score between two vectors.

It contains an abstract base class called `DistanceMetric`, which defines a common interface for all distance calculations.

```cpp
class DistanceMetric {
public:
    virtual double calculate(
        const std::vector<double>& a,
        const std::vector<double>& b
    ) const = 0;

    virtual ~DistanceMetric() = default;
};
```

The three metric classes inherit from this base class:

- `EuclideanMetric`
- `CosineMetric`
- `DotProductMetric`

Each class provides its own implementation of the `calculate()` function.

This design allows different distance formulas to be used through the same interface without changing the search algorithm.

### 3. SearchEngine

**Files:** `SearchEngine.h` and `SearchEngine.cpp`

This module performs the actual similarity search.

It takes the vector store, a query vector, the required number of results (`k`), and a distance metric as arguments.

The search process works as follows:

1. Iterates through all the vectors present in the store.
2. Calculates the distance between each stored vector and the query vector.
3. Stores the ID and calculated distance in a `SearchResult`.
4. Sorts the results in ascending order of distance.
5. Returns only the first `k` results.

The important part here is that the search engine does not depend on any particular distance formula.

It receives a reference to the abstract `DistanceMetric` class and calls its `calculate()` function. This allows the same search implementation to work with all three metrics.

### 4. Logger

**Files:** `Logger.h` and `Logger.cpp`

This module handles file operations and maintains a record of changes made to the vector store.

Since the vectors themselves are stored in memory, their state would otherwise be lost when the application closes.

To handle this, the logger records every successful insertion and deletion in a text file.

Each log entry contains:

- A sequence number
- The operation performed (`INSERT` or `DELETE`)
- The vector ID
- The vector values, in the case of an insertion

The logger also validates entries and maintains increasing sequence numbers.

When the application starts again, these records can be read and used to reconstruct the previous state of the vector store.

### 5. VectorEngine

**Files:** `VectorEngine.h` and `VectorEngine.cpp`

This module connects all the other modules and acts as the main interface between the CLI and the underlying implementation.

It contains objects of:

- `VectorStore`
- `SearchEngine`
- `Logger`

Its functions include:

- `insert()` – Validates and inserts or updates vectors while recording the operation.
- `remove()` – Deletes vectors and records the deletion.
- `search()` – Selects the requested distance metric and passes it to the search engine.
- `recover()` – Reads the log entries and replays the recorded operations to reconstruct the vector store.

Instead of having the CLI directly interact with each individual module, it communicates with the `VectorEngine`, which coordinates the operations.

---

## Test Cases

The project includes four separate test files to check the behaviour of the individual modules and the interaction between them.

The tests are integrated with CMake and can be executed using CTest.

### 1. test_distance.cpp

Tests the three distance calculation methods:

- Euclidean distance
- Cosine distance
- Dot-product-based distance

It checks the calculated values against expected results and also tests invalid dimensions, empty vectors, and zero vectors for cosine distance.

### 2. test_storage.cpp

Tests the functionality of the `VectorStore` module.

It covers:

- Inserting new vectors.
- Retrieving stored vectors.
- Updating an existing vector ID.
- Deleting vectors.
- Attempting to retrieve or delete non-existent IDs.
- Rejecting invalid dimensions and invalid insertions.

### 3. test_search.cpp

Tests whether the search engine correctly returns the closest vectors.

It covers:

- Searching through more than 20 stored vectors.
- Retrieving the top-3 and top-5 results.
- Searching using different distance metrics.
- Searching an empty store.
- Handling `k = 0` and `k` greater than the number of stored vectors.
- Handling mismatched query dimensions.
- Checking how updates and deletions affect search results.

### 4. test_recovery.cpp

Tests whether the engine can reconstruct its state using the operation log.

The test inserts five vectors, deletes two of them, and records the search results.

The engine is then destroyed and recreated using the same log file. After calling `recover()`, the test checks whether the recovered vector count and search results match the original state.

### Running the tests

After building the project, run:

```bash
ctest --test-dir build --output-on-failure
```

All four test suites passed during the final testing of the project.

---

## OOPs Learning

One of the main things I wanted to understand through this project was how OOP concepts are actually used when building something rather than just implementing isolated examples.

Here are the concepts used in Mini-VectorForge and where they appear in the code.

### 1. Classes and Objects

A class acts as a blueprint that defines the data and functions associated with an object.

For example, `VectorStore` is a class that defines how vectors are stored and managed.

```cpp
class VectorStore {
private:
    std::unordered_map<std::string, std::vector<double>> vectors;
    std::size_t dimension;

public:
    explicit VectorStore(std::size_t dim);
    bool insert(const std::string& id,
                const std::vector<double>& values);
};
```

An object of this class is created inside `VectorEngine`:

```cpp
VectorStore store;
```

The object can then use the functions defined by its class to manage the vectors.

### 2. Encapsulation

Encapsulation means keeping the internal data of a class protected and providing controlled access to it through public functions.

In `VectorStore`, the vector map and dimension are private:

```cpp
private:
    std::unordered_map<std::string, std::vector<double>> vectors;
    std::size_t dimension;
```

The public functions such as `insert()`, `remove()` and `get()` provide access to the data.

This prevents other modules from directly modifying the internal storage and allows the class to perform validation before making changes.

### 3. Abstraction

Abstraction means exposing what an object can do while hiding the details of how it performs the operation.

The `DistanceMetric` class demonstrates this:

```cpp
virtual double calculate(
    const std::vector<double>& a,
    const std::vector<double>& b
) const = 0;
```

The base class defines what every metric must provide, but it does not specify how the calculation is performed.

The actual formulas are implemented in the derived classes.

This allows the search engine to use a distance metric without needing to know its internal calculation.

### 4. Inheritance

Inheritance allows one class to acquire the interface and behaviour of another class.

In this project, the three metric classes inherit from `DistanceMetric`.

```cpp
class EuclideanMetric : public DistanceMetric {
public:
    double calculate(
        const std::vector<double>& a,
        const std::vector<double>& b
    ) const override;
};
```

Similarly, `CosineMetric` and `DotProductMetric` also inherit from the same base class.

This avoids having to define a completely separate interface for every metric.

### 5. Polymorphism

Polymorphism allows the same function call to behave differently depending on the object it is being used with.

In this project, the `calculate()` function is declared as virtual in the base class and overridden by the derived classes.

The search engine accepts a general reference:

```cpp
const DistanceMetric& metric
```

It then calls:

```cpp
metric.calculate(query, entry.second);
```

Even though the search engine only knows that it has a `DistanceMetric` reference, the appropriate derived class implementation is called at runtime.

For example, passing an `EuclideanMetric` object performs Euclidean distance calculation, while passing a `CosineMetric` object performs cosine distance calculation.

This is runtime polymorphism and is what allows the search implementation to remain independent of the specific distance formula.

### 6. Composition

Composition is when a class contains objects of other classes as its members.

`VectorEngine` demonstrates this concept:

```cpp
class VectorEngine {
private:
    VectorStore store;
    SearchEngine searchEngine;
    Logger logger;
};
```

Instead of implementing storage, searching and logging all inside one large class, `VectorEngine` contains separate objects responsible for each task.

It coordinates them to provide the complete functionality of the application.

---

Building Mini-VectorForge helped me understand how these OOP concepts work together in a single project, especially how abstraction, inheritance and polymorphism can make code more flexible and easier to extend.

## Limitations and Future Improvements

The current implementation uses a brute-force search approach, where every stored vector is checked against the query vector. While this works well for smaller datasets, the number of distance calculations increases as the number of stored vectors grows.

Some possible improvements for future versions include:

- **IVF (Inverted File Index):** Dividing vectors into clusters and searching only through selected clusters instead of scanning the entire store.
- **HNSW (Hierarchical Navigable Small World):** Using a graph-based indexing structure to navigate towards similar vectors without checking every stored vector.
- **Performance Benchmarking:** Comparing brute-force search, IVF and HNSW in terms of search time, memory usage and accuracy.
- **Index Persistence:** Saving the indexing structure so that it does not need to be rebuilt every time the application restarts.

These improvements could make the engine more efficient when working with larger datasets. The current project focuses on implementing the fundamental storage, distance calculation and search operations before exploring more advanced indexing techniques.

