
cmake_minimum_required(VERSION 3.16)

project(MiniVectorForge)

# Use C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find header files
include_directories(include)

# Create the main executable
add_executable(VectorForge

    main.cpp

    src/VectorStore.cpp
    src/DistanceMetric.cpp
    src/SearchEngine.cpp
    src/Logger.cpp
    src/VectorEngine.cpp

)
