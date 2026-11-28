#include "Logger.h"

#include <sstream>
#include <stdexcept>
#include <iomanip>

// Constructor
Logger::Logger(const std::string& file)
    : filename(file), sequenceNumber(0)
{
    // First, check the existing log to find the latest sequence number
    std::ifstream existingFile(filename);

    if (existingFile.is_open()) {
        std::string line;

        while (std::getline(existingFile, line)) {
            if (line.empty()) continue;

            std::stringstream ss(line);
            std::string sequenceText;

            if (!std::getline(ss, sequenceText, '|')) {
                throw std::runtime_error("Invalid log file");
            }

            std::size_t currentSequence;

            try {
                currentSequence = std::stoull(sequenceText);
            }
            catch (...) {
                throw std::runtime_error("Invalid sequence number in log");
            }

            if (currentSequence <= sequenceNumber) {
                throw std::runtime_error("Log sequence numbers are not increasing");
            }

            sequenceNumber = currentSequence;
        }

        existingFile.close();
    }

    // Open the file in append mode
    logFile.open(filename, std::ios::app);

    if (!logFile.is_open()) {
        throw std::runtime_error("Could not open log file");
    }
}


// Log an INSERT operation
void Logger::logInsert(const std::string& id,
                       const std::vector<double>& values)
{
    if (id.empty() || id.find('|') != std::string::npos ||
        id.find('\n') != std::string::npos ||
        id.find('\r') != std::string::npos) {
        throw std::invalid_argument("Invalid ID for logging");
    }

    if (values.empty()) {
        throw std::invalid_argument("Cannot log an empty vector");
    }

    if (!logFile.is_open()) {
        throw std::runtime_error("Log file is closed");
    }

    std::size_t nextSequence = sequenceNumber + 1;

    logFile << nextSequence << "|INSERT|" << id << "|";

    // Write vector values separated by commas
    for (std::size_t i = 0; i < values.size(); i++) {
        if (i > 0) {
            logFile << ",";
        }

        logFile << std::setprecision(17) << values[i];
    }

    logFile << "\n";

    // Force the data to be written
    logFile.flush();

    if (!logFile) {
        throw std::runtime_error("Failed to write INSERT to log");
    }

    // Update sequence only after successful writing
    sequenceNumber = nextSequence;
}


// Log a DELETE operation
void Logger::logDelete(const std::string& id)
{
    if (id.empty() || id.find('|') != std::string::npos ||
        id.find('\n') != std::string::npos ||
        id.find('\r') != std::string::npos) {
        throw std::invalid_argument("Invalid ID for logging");
    }

    if (!logFile.is_open()) {
        throw std::runtime_error("Log file is closed");
    }

    std::size_t nextSequence = sequenceNumber + 1;

    logFile << nextSequence << "|DELETE|" << id << "\n";

    logFile.flush();

    if (!logFile) {
        throw std::runtime_error("Failed to write DELETE to log");
    }

    sequenceNumber = nextSequence;
}


// Read all operations from the log file
std::vector<LogEntry> Logger::readEntries() const
{
    std::ifstream inputFile(filename);

    if (!inputFile.is_open()) {
        throw std::runtime_error("Could not read log file");
    }

    std::vector<LogEntry> entries;
    std::string line;
    std::size_t previousSequence = 0;

    while (std::getline(inputFile, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);

        std::string sequenceText;
        std::string operation;
        std::string id;
        std::string valuesText;

        if (!std::getline(ss, sequenceText, '|') ||
            !std::getline(ss, operation, '|') ||
            !std::getline(ss, id, '|')) {
            throw std::runtime_error("Invalid log entry");
        }

        LogEntry entry;

        try {
            std::size_t parsedCharacters = 0;
            unsigned long long parsedSequence =
                std::stoull(sequenceText, &parsedCharacters);

            if (parsedCharacters != sequenceText.size()) {
                throw std::runtime_error("Invalid sequence number");
            }

            entry.sequenceNumber =
                static_cast<std::size_t>(parsedSequence);
        }
        catch (...) {
            throw std::runtime_error("Invalid sequence number in log");
        }

        if (entry.sequenceNumber <= previousSequence) {
            throw std::runtime_error("Log sequence numbers are not increasing");
        }

        previousSequence = entry.sequenceNumber;

        entry.operation = operation;
        entry.id = id;

        if (operation == "INSERT") {
            if (!std::getline(ss, valuesText)) {
                throw std::runtime_error("Missing vector values in log");
            }

            std::stringstream valuesStream(valuesText);
            std::string value;

            while (std::getline(valuesStream, value, ',')) {
                if (value.empty()) {
                    throw std::runtime_error("Invalid vector value in log");
                }

                try {
                    std::size_t parsedCharacters = 0;
                    double number = std::stod(value, &parsedCharacters);

                    if (parsedCharacters != value.size()) {
                        throw std::runtime_error("Invalid vector value");
                    }

                    entry.values.push_back(number);
                }
                catch (...) {
                    throw std::runtime_error("Invalid vector value in log");
                }
            }

            if (entry.values.empty()) {
                throw std::runtime_error("Empty vector in log");
            }
        }
        else if (operation == "DELETE") {
            if (std::getline(ss, valuesText)) {
                throw std::runtime_error("Unexpected data in DELETE entry");
            }
        }
        else {
            throw std::runtime_error("Unknown operation in log");
        }

        entries.push_back(entry);
    }

    if (inputFile.bad()) {
        throw std::runtime_error("Error while reading log file");
    }

    inputFile.close();

    return entries;
}


// Close the log file
void Logger::close()
{
    if (logFile.is_open()) {
        logFile.flush();

        if (!logFile) {
            throw std::runtime_error("Failed to flush log file");
        }

        logFile.close();

        if (logFile.fail()) {
            throw std::runtime_error("Failed to close log file");
        }
    }
}


// Return current sequence number
std::size_t Logger::getSequenceNumber() const
{
    return sequenceNumber;
}


// Destructor
Logger::~Logger()
{
    try {
        close();
    }
    catch (...) {
        // Destructors should not throw exceptions
    }
}