#pragma once

#include <iostream>
#include <queue>
#include <stack>
#include <unordered_map>
#include <vector>
#include <string>
#include <chrono>
#include <algorithm>
#include <functional>
#include <ctime>
#include <sstream>
#include <iomanip>

enum class LogLevel {
    INFO,
    WARNING,
    ERROR,
    CRITICAL
};

struct LogEntry {
    std::string id;
    LogLevel level;
    std::string message;
    std::chrono::system_clock::time_point timestamp;
    std::string source;

    LogEntry() = default;
    LogEntry(const std::string& id, LogLevel level, const std::string& message, 
             const std::string& source = "default")
        : id(id), level(level), message(message), source(source) {
        timestamp = std::chrono::system_clock::now();
    }

    // Convert to JSON string
    std::string toJson() const;
    static LogEntry fromJson(const std::string& json);
};

class LogMonitorDSA {
private:
    // Queue for real-time log stream processing
    std::queue<LogEntry> logQueue;

    // Stack for undo / recent error tracking
    std::stack<LogEntry> errorStack;

    // Hash Map for log level count
    std::unordered_map<LogLevel, int> levelCount;

    // Priority Queue for critical error prioritization
    struct CriticalCompare {
        bool operator()(const LogEntry& a, const LogEntry& b) {
            return a.timestamp > b.timestamp;
        }
    };
    std::priority_queue<LogEntry, std::vector<LogEntry>, CriticalCompare> criticalQueue;

    // Vector for storing all logs (acts as dynamic array)
    std::vector<LogEntry> logStorage;

    // Helper functions
    std::string levelToString(LogLevel level) const;
    LogLevel stringToLevel(const std::string& level) const;
    std::string timeToString(const std::chrono::system_clock::time_point& time) const;

public:
    LogMonitorDSA();
    
    // Queue operations
    void enqueueLog(const LogEntry& log);
    LogEntry dequeueLog();
    bool isQueueEmpty() const;
    size_t getQueueSize() const;
    std::vector<LogEntry> getQueueContents() const;

    // Stack operations
    void pushError(const LogEntry& log);
    LogEntry popError();
    LogEntry peekError() const;
    bool isErrorStackEmpty() const;
    size_t getErrorStackSize() const;
    std::vector<LogEntry> getErrorStackContents() const;

    // Hash Map operations
    void incrementLevelCount(LogLevel level);
    int getLevelCount(LogLevel level) const;
    std::unordered_map<LogLevel, int> getAllLevelCounts() const;
    std::string getLevelCountsJson() const;

    // Priority Queue operations
    void addCriticalLog(const LogEntry& log);
    LogEntry getNextCriticalLog();
    bool isCriticalQueueEmpty() const;
    size_t getCriticalQueueSize() const;
    std::vector<LogEntry> getCriticalQueueContents() const;

    // Vector operations
    void addLogToStorage(const LogEntry& log);
    std::vector<LogEntry> getAllLogs() const;
    std::vector<LogEntry> getLogsByLevel(LogLevel level) const;
    void clearLogStorage();
    size_t getStorageSize() const;

    // Binary Search operations
    LogEntry* binarySearchByTimestamp(const std::chrono::system_clock::time_point& timestamp);
    std::vector<LogEntry> searchLogsInTimeRange(
        const std::chrono::system_clock::time_point& start,
        const std::chrono::system_clock::time_point& end);

    // Utility
    void processLogQueue();
    void processCriticalLogs();
    void displayLog(const LogEntry& log) const;
    std::string generateLogId();
    
    // Get all data structures state as JSON
    std::string getFullStateJson() const;
};
