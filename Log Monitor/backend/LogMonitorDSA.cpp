#include "LogMonitorDSA.h"
#include <random>

// Constructor
LogMonitorDSA::LogMonitorDSA() {
    levelCount[LogLevel::INFO] = 0;
    levelCount[LogLevel::WARNING] = 0;
    levelCount[LogLevel::ERROR] = 0;
    levelCount[LogLevel::CRITICAL] = 0;
}

// Helper functions
std::string LogMonitorDSA::levelToString(LogLevel level) const {
    switch (level) {
        case LogLevel::INFO: return "INFO";
        case LogLevel::WARNING: return "WARNING";
        case LogLevel::ERROR: return "ERROR";
        case LogLevel::CRITICAL: return "CRITICAL";
        default: return "UNKNOWN";
    }
}

LogLevel LogMonitorDSA::stringToLevel(const std::string& level) const {
    if (level == "INFO") return LogLevel::INFO;
    if (level == "WARNING") return LogLevel::WARNING;
    if (level == "ERROR") return LogLevel::ERROR;
    if (level == "CRITICAL") return LogLevel::CRITICAL;
    return LogLevel::INFO;
}

std::string LogMonitorDSA::timeToString(const std::chrono::system_clock::time_point& time) const {
    auto t = std::chrono::system_clock::to_time_t(time);
    std::tm* tm = std::localtime(&t);
    std::ostringstream oss;
    oss << std::put_time(tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

std::string LogMonitorDSA::generateLogId() {
    static int counter = 0;
    return "LOG_" + std::to_string(++counter);
}

// LogEntry JSON conversion
std::string LogEntry::toJson() const {
    auto t = std::chrono::system_clock::to_time_t(timestamp);
    std::tm* tm = std::localtime(&t);
    std::ostringstream timeStr;
    timeStr << std::put_time(tm, "%Y-%m-%d %H:%M:%S");
    
    std::string levelStr;
    switch (level) {
        case LogLevel::INFO: levelStr = "INFO"; break;
        case LogLevel::WARNING: levelStr = "WARNING"; break;
        case LogLevel::ERROR: levelStr = "ERROR"; break;
        case LogLevel::CRITICAL: levelStr = "CRITICAL"; break;
    }
    
    std::ostringstream json;
    json << "{\"id\":\"" << id << "\",";
    json << "\"level\":\"" << levelStr << "\",";
    json << "\"message\":\"" << message << "\",";
    json << "\"timestamp\":\"" << timeStr.str() << "\",";
    json << "\"source\":\"" << source << "\"}";
    return json.str();
}

// Queue operations
void LogMonitorDSA::enqueueLog(const LogEntry& log) {
    logQueue.push(log);
}

LogEntry LogMonitorDSA::dequeueLog() {
    if (logQueue.empty()) {
        throw std::runtime_error("Queue is empty");
    }
    LogEntry log = logQueue.front();
    logQueue.pop();
    return log;
}

bool LogMonitorDSA::isQueueEmpty() const {
    return logQueue.empty();
}

size_t LogMonitorDSA::getQueueSize() const {
    return logQueue.size();
}

std::vector<LogEntry> LogMonitorDSA::getQueueContents() const {
    std::queue<LogEntry> temp = logQueue;
    std::vector<LogEntry> contents;
    while (!temp.empty()) {
        contents.push_back(temp.front());
        temp.pop();
    }
    return contents;
}

// Stack operations
void LogMonitorDSA::pushError(const LogEntry& log) {
    errorStack.push(log);
}

LogEntry LogMonitorDSA::popError() {
    if (errorStack.empty()) {
        throw std::runtime_error("Stack is empty");
    }
    LogEntry log = errorStack.top();
    errorStack.pop();
    return log;
}

LogEntry LogMonitorDSA::peekError() const {
    if (errorStack.empty()) {
        throw std::runtime_error("Stack is empty");
    }
    return errorStack.top();
}

bool LogMonitorDSA::isErrorStackEmpty() const {
    return errorStack.empty();
}

size_t LogMonitorDSA::getErrorStackSize() const {
    return errorStack.size();
}

std::vector<LogEntry> LogMonitorDSA::getErrorStackContents() const {
    std::stack<LogEntry> temp = errorStack;
    std::vector<LogEntry> contents;
    while (!temp.empty()) {
        contents.push_back(temp.top());
        temp.pop();
    }
    std::reverse(contents.begin(), contents.end());
    return contents;
}

// Hash Map operations
void LogMonitorDSA::incrementLevelCount(LogLevel level) {
    levelCount[level]++;
}

int LogMonitorDSA::getLevelCount(LogLevel level) const {
    auto it = levelCount.find(level);
    if (it != levelCount.end()) return it->second;
    return 0;
}

std::unordered_map<LogLevel, int> LogMonitorDSA::getAllLevelCounts() const {
    return levelCount;
}

std::string LogMonitorDSA::getLevelCountsJson() const {
    std::ostringstream json;
    json << "{\"INFO\":" << levelCount.at(LogLevel::INFO) << ",";
    json << "\"WARNING\":" << levelCount.at(LogLevel::WARNING) << ",";
    json << "\"ERROR\":" << levelCount.at(LogLevel::ERROR) << ",";
    json << "\"CRITICAL\":" << levelCount.at(LogLevel::CRITICAL) << "}";
    return json.str();
}

// Priority Queue operations
void LogMonitorDSA::addCriticalLog(const LogEntry& log) {
    criticalQueue.push(log);
}

LogEntry LogMonitorDSA::getNextCriticalLog() {
    if (criticalQueue.empty()) {
        throw std::runtime_error("Priority queue is empty");
    }
    LogEntry log = criticalQueue.top();
    criticalQueue.pop();
    return log;
}

bool LogMonitorDSA::isCriticalQueueEmpty() const {
    return criticalQueue.empty();
}

size_t LogMonitorDSA::getCriticalQueueSize() const {
    return criticalQueue.size();
}

std::vector<LogEntry> LogMonitorDSA::getCriticalQueueContents() const {
    std::priority_queue<LogEntry, std::vector<LogEntry>, CriticalCompare> temp = criticalQueue;
    std::vector<LogEntry> contents;
    while (!temp.empty()) {
        contents.push_back(temp.top());
        temp.pop();
    }
    return contents;
}

// Vector operations
void LogMonitorDSA::addLogToStorage(const LogEntry& log) {
    logStorage.push_back(log);
}

std::vector<LogEntry> LogMonitorDSA::getAllLogs() const {
    return logStorage;
}

std::vector<LogEntry> LogMonitorDSA::getLogsByLevel(LogLevel level) const {
    std::vector<LogEntry> filtered;
    for (const auto& log : logStorage) {
        if (log.level == level) filtered.push_back(log);
    }
    return filtered;
}

void LogMonitorDSA::clearLogStorage() {
    logStorage.clear();
}

size_t LogMonitorDSA::getStorageSize() const {
    return logStorage.size();
}

// Binary Search operations
LogEntry* LogMonitorDSA::binarySearchByTimestamp(const std::chrono::system_clock::time_point& timestamp) {
    if (logStorage.empty()) return nullptr;
    
    std::sort(logStorage.begin(), logStorage.end(), 
        [](const LogEntry& a, const LogEntry& b) {
            return a.timestamp < b.timestamp;
        });

    int left = 0, right = static_cast<int>(logStorage.size()) - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (logStorage[mid].timestamp == timestamp) return &logStorage[mid];
        if (logStorage[mid].timestamp < timestamp) left = mid + 1;
        else right = mid - 1;
    }
    return nullptr;
}

std::vector<LogEntry> LogMonitorDSA::searchLogsInTimeRange(
    const std::chrono::system_clock::time_point& start,
    const std::chrono::system_clock::time_point& end) {
    
    std::vector<LogEntry> result;
    std::sort(logStorage.begin(), logStorage.end(), 
        [](const LogEntry& a, const LogEntry& b) {
            return a.timestamp < b.timestamp;
        });

    auto itStart = std::lower_bound(logStorage.begin(), logStorage.end(), start,
        [](const LogEntry& log, const std::chrono::system_clock::time_point& time) {
            return log.timestamp < time;
        });

    auto itEnd = std::upper_bound(logStorage.begin(), logStorage.end(), end,
        [](const std::chrono::system_clock::time_point& time, const LogEntry& log) {
            return time < log.timestamp;
        });

    for (auto it = itStart; it != itEnd; ++it) {
        result.push_back(*it);
    }
    return result;
}

// Utility functions
void LogMonitorDSA::processLogQueue() {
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
}

void LogMonitorDSA::processCriticalLogs() {
    while (!isCriticalQueueEmpty()) {
        getNextCriticalLog();
    }
}

void LogMonitorDSA::displayLog(const LogEntry& log) const {
    std::cout << "[" << levelToString(log.level) << "] "
              << timeToString(log.timestamp)
              << " | " << log.id
              << " | " << log.message << std::endl;
}

std::string LogMonitorDSA::getFullStateJson() const {
    std::ostringstream json;
    json << "{";
    
    // Queue
    json << "\"queue\":{";
    json << "\"size\":" << getQueueSize() << ",";
    json << "\"items\":[";
    auto queueContents = getQueueContents();
    for (size_t i = 0; i < queueContents.size(); ++i) {
        json << queueContents[i].toJson();
        if (i < queueContents.size() - 1) json << ",";
    }
    json << "],\"type\":\"FIFO - Real-time Processing\"},";
    
    // Stack
    json << "\"stack\":{";
    json << "\"size\":" << getErrorStackSize() << ",";
    json << "\"items\":[";
    auto stackContents = getErrorStackContents();
    for (size_t i = 0; i < stackContents.size(); ++i) {
        json << stackContents[i].toJson();
        if (i < stackContents.size() - 1) json << ",";
    }
    json << "],\"type\":\"LIFO - Undo/Error Tracking\"},";
    
    // Hash Map
    json << "\"hashmap\":" << getLevelCountsJson() << ",";
    json << "\"hashmapType\":\"O(1) Level Counts\",";
    
    // Priority Queue
    json << "\"priorityQueue\":{";
    json << "\"size\":" << getCriticalQueueSize() << ",";
    json << "\"items\":[";
    auto pqContents = getCriticalQueueContents();
    for (size_t i = 0; i < pqContents.size(); ++i) {
        json << pqContents[i].toJson();
        if (i < pqContents.size() - 1) json << ",";
    }
    json << "],\"type\":\"Priority - Critical Errors\"},";
    
    // Vector
    json << "\"vector\":{";
    json << "\"size\":" << getStorageSize() << ",";
    json << "\"items\":[";
    for (size_t i = 0; i < logStorage.size(); ++i) {
        json << logStorage[i].toJson();
        if (i < logStorage.size() - 1) json << ",";
    }
    json << "],\"type\":\"Dynamic Array - All Logs\"}";
    
    json << "}";
    return json.str();
}
