#pragma once

#include <string>
#include <vector>
#include <fstream>
#include <cstddef>

// Represents one operation stored in the log file
struct LogEntry {
    std::size_t sequenceNumber;
    std::string operation;
    std::string id;
    std::vector<double> values;
};

class Logger {
private:
    std::string filename;
    std::ofstream logFile;
    std::size_t sequenceNumber;

public:
    explicit Logger(const std::string& file);

    // Prevent copying Logger objects
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    void logInsert(const std::string& id,
                   const std::vector<double>& values);

    void logDelete(const std::string& id);

    // Read all operations from the log
    std::vector<LogEntry> readEntries() const;

    void close();

    std::size_t getSequenceNumber() const;

    ~Logger();
};