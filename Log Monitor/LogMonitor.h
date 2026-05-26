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
};

class LogMonitor {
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

    // Helper function to convert LogLevel to string
    std::string levelToString(LogLevel level) const;

public:
    LogMonitor();
    ~LogMonitor() = default;

    // Queue operations - Real-time log stream processing
    void enqueueLog(const LogEntry& log);
    LogEntry dequeueLog();
    bool isQueueEmpty() const;
    size_t getQueueSize() const;
    void processLogQueue();

    // Stack operations - Undo / Recent error tracking
    void pushError(const LogEntry& log);
    LogEntry popError();
    LogEntry peekError() const;
    bool isErrorStackEmpty() const;
    size_t getErrorStackSize() const;
    void undoLastError();

    // Hash Map operations - Log level count
    void incrementLevelCount(LogLevel level);
    int getLevelCount(LogLevel level) const;
    void displayLevelCounts() const;
    std::unordered_map<LogLevel, int> getAllLevelCounts() const;

    // Priority Queue operations - Critical error prioritization
    void addCriticalLog(const LogEntry& log);
    LogEntry getNextCriticalLog();
    bool isCriticalQueueEmpty() const;
    size_t getCriticalQueueSize() const;
    void processCriticalLogs();

    // Vector operations - Store logs
    void addLogToStorage(const LogEntry& log);
    std::vector<LogEntry> getAllLogs() const;
    std::vector<LogEntry> getLogsByLevel(LogLevel level) const;
    void clearLogStorage();
    size_t getStorageSize() const;

    // Binary Search operations - Search logs by timestamp
    LogEntry* binarySearchByTimestamp(const std::chrono::system_clock::time_point& timestamp);
    std::vector<LogEntry> searchLogsInTimeRange(
        const std::chrono::system_clock::time_point& start,
        const std::chrono::system_clock::time_point& end);
    
    // Utility functions
    void displayLog(const LogEntry& log) const;
    void generateSampleLogs(int count = 10);
};
