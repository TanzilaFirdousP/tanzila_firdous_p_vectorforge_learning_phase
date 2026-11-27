#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

// Responsible for logging operations and supporting recovery.

class Logger {

private:
    std::ofstream file;
    int sequenceNumber;

public:
    // Constructor
    // Log INSERT operations
    // Log DELETE operations
    // Destructor

    // Prevent copying of Logger objects
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
};