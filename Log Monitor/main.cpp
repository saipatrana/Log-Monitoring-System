#include "LogMonitor.h"
#include <iostream>

void printSeparator(const std::string& title) {
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "  " << title << std::endl;
    std::cout << std::string(60, '=') << std::endl;
}

int main() {
    LogMonitor monitor;

    printSeparator("LOG MONITORING SYSTEM DEMONSTRATION");
    std::cout << "\nData Structures Used:" << std::endl;
    std::cout << "  - Queue: Real-time log stream processing (FIFO)" << std::endl;
    std::cout << "  - Stack: Undo / Recent error tracking (LIFO)" << std::endl;
    std::cout << "  - Hash Map: Log level count (O(1) lookup)" << std::endl;
    std::cout << "  - Priority Queue: Critical error prioritization" << std::endl;
    std::cout << "  - Vector: Log storage (dynamic array)" << std::endl;
    std::cout << "  - Binary Search: Search logs by timestamp (O(log n))" << std::endl;

    // ============================================
    // 1. Generate and enqueue sample logs (QUEUE)
    // ============================================
    printSeparator("1. QUEUE - Real-time Log Stream Processing");
    std::cout << "Generating 15 sample logs and enqueuing them...\n" << std::endl;
    monitor.generateSampleLogs(15);
    std::cout << "\nQueue size: " << monitor.getQueueSize() << std::endl;

    // ============================================
    // 2. Process the queue
    // ============================================
    printSeparator("2. Processing Log Queue");
    monitor.processLogQueue();

    // ============================================
    // 3. Display Hash Map counts
    // ============================================
    printSeparator("3. HASH MAP - Log Level Counts");
    monitor.displayLevelCounts();

    // ============================================
    // 4. Stack - Error tracking
    // ============================================
    printSeparator("4. STACK - Recent Error Tracking (LIFO)");
    std::cout << "Error stack size: " << monitor.getErrorStackSize() << std::endl;
    
    if (!monitor.isErrorStackEmpty()) {
        std::cout << "\nMost recent error (peek):" << std::endl;
        LogEntry recentError = monitor.peekError();
        monitor.displayLog(recentError);
        
        std::cout << "\nUndoing last 2 errors:" << std::endl;
        monitor.undoLastError();
        monitor.undoLastError();
        std::cout << "Error stack size after undo: " << monitor.getErrorStackSize() << std::endl;
    }

    // ============================================
    // 5. Priority Queue - Critical errors
    // ============================================
    printSeparator("5. PRIORITY QUEUE - Critical Error Prioritization");
    std::cout << "Critical queue size: " << monitor.getCriticalQueueSize() << std::endl;
    monitor.processCriticalLogs();

    // ============================================
    // 6. Vector - Log storage
    // ============================================
    printSeparator("6. VECTOR - Log Storage");
    std::cout << "Total logs stored: " << monitor.getStorageSize() << std::endl;
    
    std::cout << "\nAll ERROR level logs:" << std::endl;
    std::vector<LogEntry> errorLogs = monitor.getLogsByLevel(LogLevel::ERROR);
    for (const auto& log : errorLogs) {
        monitor.displayLog(log);
    }

    // ============================================
    // 7. Binary Search - Search by timestamp
    // ============================================
    printSeparator("7. BINARY SEARCH - Search by Timestamp");
    
    auto allLogs = monitor.getAllLogs();
    if (!allLogs.empty()) {
        // Sort logs by timestamp for binary search
        std::sort(allLogs.begin(), allLogs.end(), 
            [](const LogEntry& a, const LogEntry& b) {
                return a.timestamp < b.timestamp;
            });
        
        // Search for a log in the middle
        size_t midIndex = allLogs.size() / 2;
        auto targetTime = allLogs[midIndex].timestamp;
        
        std::cout << "Searching for log at middle index (" << midIndex << ")..." << std::endl;
        LogEntry* found = monitor.binarySearchByTimestamp(targetTime);
        
        if (found) {
            std::cout << "Found log:" << std::endl;
            monitor.displayLog(*found);
        } else {
            std::cout << "Log not found." << std::endl;
        }

        // Search in time range
        std::cout << "\nSearching logs in time range (first 5 logs):" << std::endl;
        if (allLogs.size() >= 5) {
            auto startTime = allLogs[0].timestamp;
            auto endTime = allLogs[4].timestamp;
            
            auto rangeLogs = monitor.searchLogsInTimeRange(startTime, endTime);
            std::cout << "Found " << rangeLogs.size() << " logs in range." << std::endl;
            for (const auto& log : rangeLogs) {
                monitor.displayLog(log);
            }
        }
    }

    // ============================================
    // Summary
    // ============================================
    printSeparator("SUMMARY");
    std::cout << "Final Statistics:" << std::endl;
    std::cout << "  - Queue size: " << monitor.getQueueSize() << std::endl;
    std::cout << "  - Error stack size: " << monitor.getErrorStackSize() << std::endl;
    std::cout << "  - Critical queue size: " << monitor.getCriticalQueueSize() << std::endl;
    std::cout << "  - Total logs stored: " << monitor.getStorageSize() << std::endl;
    monitor.displayLevelCounts();

    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "  Log Monitoring System Demo Complete!" << std::endl;
    std::cout << std::string(60, '=') << std::endl;

    return 0;
}
