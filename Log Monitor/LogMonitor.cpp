#include "LogMonitor.h"
#include <iomanip>
#include <sstream>
#include <random>

// Constructor
LogMonitor::LogMonitor() {
    // Initialize level counts
    levelCount[LogLevel::INFO] = 0;
    levelCount[LogLevel::WARNING] = 0;
    levelCount[LogLevel::ERROR] = 0;
    levelCount[LogLevel::CRITICAL] = 0;
}

// Helper function to convert LogLevel to string
std::string LogMonitor::levelToString(LogLevel level) const {
    switch (level) {
        case LogLevel::INFO: return "INFO";
        case LogLevel::WARNING: return "WARNING";
        case LogLevel::ERROR: return "ERROR";
        case LogLevel::CRITICAL: return "CRITICAL";
        default: return "UNKNOWN";
    }
}

// ==================== QUEUE OPERATIONS ====================
// Real-time log stream processing (FIFO)

void LogMonitor::enqueueLog(const LogEntry& log) {
    logQueue.push(log);
    std::cout << "[QUEUE] Log enqueued: " << log.id << " (" << levelToString(log.level) << ")" << std::endl;
}

LogEntry LogMonitor::dequeueLog() {
    if (logQueue.empty()) {
        throw std::runtime_error("Queue is empty");
    }
    LogEntry log = logQueue.front();
    logQueue.pop();
    std::cout << "[QUEUE] Log dequeued: " << log.id << std::endl;
    return log;
}

bool LogMonitor::isQueueEmpty() const {
    return logQueue.empty();
}

size_t LogMonitor::getQueueSize() const {
    return logQueue.size();
}

void LogMonitor::processLogQueue() {
    std::cout << "\n[QUEUE] Processing log queue..." << std::endl;
    while (!isQueueEmpty()) {
        LogEntry log = dequeueLog();
        addLogToStorage(log);
        incrementLevelCount(log.level);
        
        if (log.level == LogLevel::ERROR || log.level == LogLevel::CRITICAL) {
            pushError(log);
        }
        if (log.level == LogLevel::CRITICAL) {
            addCriticalLog(log);
        }
    }
    std::cout << "[QUEUE] Queue processing complete." << std::endl;
}

// ==================== STACK OPERATIONS ====================
// Undo / Recent error tracking (LIFO)

void LogMonitor::pushError(const LogEntry& log) {
    errorStack.push(log);
    std::cout << "[STACK] Error pushed to stack: " << log.id << std::endl;
}

LogEntry LogMonitor::popError() {
    if (errorStack.empty()) {
        throw std::runtime_error("Error stack is empty");
    }
    LogEntry log = errorStack.top();
    errorStack.pop();
    std::cout << "[STACK] Error popped from stack: " << log.id << std::endl;
    return log;
}

LogEntry LogMonitor::peekError() const {
    if (errorStack.empty()) {
        throw std::runtime_error("Error stack is empty");
    }
    return errorStack.top();
}

bool LogMonitor::isErrorStackEmpty() const {
    return errorStack.empty();
}

size_t LogMonitor::getErrorStackSize() const {
    return errorStack.size();
}

void LogMonitor::undoLastError() {
    if (isErrorStackEmpty()) {
        std::cout << "[STACK] No errors to undo." << std::endl;
        return;
    }
    LogEntry log = popError();
    std::cout << "[STACK] Undoing last error: " << log.id << " - " << log.message << std::endl;
}

// ==================== HASH MAP OPERATIONS ====================
// Log level count (O(1) average time complexity)

void LogMonitor::incrementLevelCount(LogLevel level) {
    levelCount[level]++;
}

int LogMonitor::getLevelCount(LogLevel level) const {
    auto it = levelCount.find(level);
    if (it != levelCount.end()) {
        return it->second;
    }
    return 0;
}

void LogMonitor::displayLevelCounts() const {
    std::cout << "\n[HASH MAP] Log Level Counts:" << std::endl;
    std::cout << "  INFO:     " << levelCount.at(LogLevel::INFO) << std::endl;
    std::cout << "  WARNING:  " << levelCount.at(LogLevel::WARNING) << std::endl;
    std::cout << "  ERROR:    " << levelCount.at(LogLevel::ERROR) << std::endl;
    std::cout << "  CRITICAL: " << levelCount.at(LogLevel::CRITICAL) << std::endl;
}

std::unordered_map<LogLevel, int> LogMonitor::getAllLevelCounts() const {
    return levelCount;
}

// ==================== PRIORITY QUEUE OPERATIONS ====================
// Critical error prioritization (highest priority first)

void LogMonitor::addCriticalLog(const LogEntry& log) {
    criticalQueue.push(log);
    std::cout << "[PRIORITY QUEUE] Critical log added: " << log.id << std::endl;
}

LogEntry LogMonitor::getNextCriticalLog() {
    if (criticalQueue.empty()) {
        throw std::runtime_error("Critical queue is empty");
    }
    LogEntry log = criticalQueue.top();
    criticalQueue.pop();
    std::cout << "[PRIORITY QUEUE] Processing critical log: " << log.id << std::endl;
    return log;
}

bool LogMonitor::isCriticalQueueEmpty() const {
    return criticalQueue.empty();
}

size_t LogMonitor::getCriticalQueueSize() const {
    return criticalQueue.size();
}

void LogMonitor::processCriticalLogs() {
    std::cout << "\n[PRIORITY QUEUE] Processing critical logs..." << std::endl;
    while (!isCriticalQueueEmpty()) {
        LogEntry log = getNextCriticalLog();
        std::cout << "  Handling critical issue: " << log.message << std::endl;
    }
    std::cout << "[PRIORITY QUEUE] All critical logs processed." << std::endl;
}

// ==================== VECTOR OPERATIONS ====================
// Store logs (dynamic array with O(1) amortized append)

void LogMonitor::addLogToStorage(const LogEntry& log) {
    logStorage.push_back(log);
}

std::vector<LogEntry> LogMonitor::getAllLogs() const {
    return logStorage;
}

std::vector<LogEntry> LogMonitor::getLogsByLevel(LogLevel level) const {
    std::vector<LogEntry> filtered;
    for (const auto& log : logStorage) {
        if (log.level == level) {
            filtered.push_back(log);
        }
    }
    return filtered;
}

void LogMonitor::clearLogStorage() {
    logStorage.clear();
}

size_t LogMonitor::getStorageSize() const {
    return logStorage.size();
}

// ==================== BINARY SEARCH OPERATIONS ====================
// Search logs by timestamp (O(log n) time complexity)

// Binary search helper - assumes logs are sorted by timestamp
LogEntry* LogMonitor::binarySearchByTimestamp(const std::chrono::system_clock::time_point& timestamp) {
    if (logStorage.empty()) {
        return nullptr;
    }

    // Sort logs by timestamp if not already sorted
    std::sort(logStorage.begin(), logStorage.end(), 
        [](const LogEntry& a, const LogEntry& b) {
            return a.timestamp < b.timestamp;
        });

    int left = 0;
    int right = static_cast<int>(logStorage.size()) - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        
        if (logStorage[mid].timestamp == timestamp) {
            return &logStorage[mid];
        }
        
        if (logStorage[mid].timestamp < timestamp) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    
    return nullptr;
}

std::vector<LogEntry> LogMonitor::searchLogsInTimeRange(
    const std::chrono::system_clock::time_point& start,
    const std::chrono::system_clock::time_point& end) {
    
    std::vector<LogEntry> result;

    // Sort logs by timestamp
    std::sort(logStorage.begin(), logStorage.end(), 
        [](const LogEntry& a, const LogEntry& b) {
            return a.timestamp < b.timestamp;
        });

    // Find lower bound (first log >= start)
    auto itStart = std::lower_bound(logStorage.begin(), logStorage.end(), start,
        [](const LogEntry& log, const std::chrono::system_clock::time_point& time) {
            return log.timestamp < time;
        });

    // Find upper bound (first log > end)
    auto itEnd = std::upper_bound(logStorage.begin(), logStorage.end(), end,
        [](const std::chrono::system_clock::time_point& time, const LogEntry& log) {
            return time < log.timestamp;
        });

    for (auto it = itStart; it != itEnd; ++it) {
        result.push_back(*it);
    }

    return result;
}

// ==================== UTILITY FUNCTIONS ====================

void LogMonitor::displayLog(const LogEntry& log) const {
    auto time = std::chrono::system_clock::to_time_t(log.timestamp);
    std::tm* tm = std::localtime(&time);
    
    std::cout << "[" << levelToString(log.level) << "] "
              << std::put_time(tm, "%Y-%m-%d %H:%M:%S")
              << " | " << log.id
              << " | " << log.source
              << " | " << log.message << std::endl;
}

void LogMonitor::generateSampleLogs(int count) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> levelDist(0, 3);
    
    std::vector<std::string> infoMessages = {
        "Application started",
        "User logged in",
        "Data saved successfully",
        "Connection established",
        "Cache refreshed"
    };
    
    std::vector<std::string> warningMessages = {
        "High memory usage detected",
        "Slow query execution",
        "Disk space running low",
        "Network latency high",
        "Deprecated API usage"
    };
    
    std::vector<std::string> errorMessages = {
        "Database connection failed",
        "File not found",
        "Invalid user input",
        "Service timeout",
        "Authentication failed"
    };
    
    std::vector<std::string> criticalMessages = {
        "System crash detected",
        "Data corruption found",
        "Security breach attempt",
        "Service completely down",
        "Critical data loss"
    };

    for (int i = 0; i < count; ++i) {
        LogLevel level = static_cast<LogLevel>(levelDist(gen));
        std::string message;
        
        switch (level) {
            case LogLevel::INFO:
                message = infoMessages[i % infoMessages.size()];
                break;
            case LogLevel::WARNING:
                message = warningMessages[i % warningMessages.size()];
                break;
            case LogLevel::ERROR:
                message = errorMessages[i % errorMessages.size()];
                break;
            case LogLevel::CRITICAL:
                message = criticalMessages[i % criticalMessages.size()];
                break;
        }

        std::string id = "LOG_" + std::to_string(i + 1);
        LogEntry log(id, level, message, "System");
        
        enqueueLog(log);
    }
}
