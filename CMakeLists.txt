
cmake_minimum_required(VERSION 3.16)

project(MiniVectorForge)

# Use C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find header files
include_directories(include)


# MAIN APPLICATION

add_executable(VectorForge

    main.cpp

    src/VectorStore.cpp
    src/DistanceMetric.cpp
    src/SearchEngine.cpp
    src/Logger.cpp
    src/VectorEngine.cpp

)


# ENABLE AUTOMATED TESTING

enable_testing()


# TEST 1: DISTANCE METRICS

add_executable(test_distance

    tests/test_distance.cpp
    src/DistanceMetric.cpp

)

add_test(NAME DistanceMetricTests COMMAND test_distance)


# TEST 2: VECTOR STORAGE

add_executable(test_storage

    tests/test_storage.cpp
    src/VectorStore.cpp

)

add_test(NAME VectorStoreTests COMMAND test_storage)


# TEST 3: SEARCH ENGINE

add_executable(test_search

    tests/test_search.cpp
    src/SearchEngine.cpp
    src/VectorStore.cpp
    src/DistanceMetric.cpp

)

add_test(NAME SearchEngineTests COMMAND test_search)


# TEST 4: CRASH RECOVERY

add_executable(test_recovery

    tests/test_recovery.cpp
    src/VectorEngine.cpp
    src/VectorStore.cpp
    src/SearchEngine.cpp
    src/DistanceMetric.cpp
    src/Logger.cpp

)

add_test(NAME RecoveryTests COMMAND test_recovery)
