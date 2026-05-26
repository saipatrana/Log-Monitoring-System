#!/usr/bin/env python3
"""
DSA-Based Log Monitoring System - Backend Server
Serves REST API and static files for the frontend
"""

from http.server import HTTPServer, BaseHTTPRequestHandler
import json
import random
import time
from datetime import datetime
from urllib.parse import parse_qs, urlparse
import os

# In-memory data structures simulating the C++ DSA implementation
class LogEntry:
    def __init__(self, log_id, level, message, source="System"):
        self.id = log_id
        self.level = level
        self.message = message
        self.source = source
        self.timestamp = datetime.now().isoformat()
    
    def to_dict(self):
        return {
            "id": self.id,
            "level": self.level,
            "message": self.message,
            "timestamp": self.timestamp,
            "source": self.source
        }

class LogMonitorDSA:
    def __init__(self):
        # Queue (FIFO) - Real-time log stream processing
        self.log_queue = []
        
        # Stack (LIFO) - Undo/Recent error tracking
        self.error_stack = []
        
        # Hash Map - Log level counts
        self.level_counts = {"INFO": 0, "WARNING": 0, "ERROR": 0, "CRITICAL": 0}
        
        # Priority Queue - Critical error prioritization
        self.critical_queue = []
        
        # Vector - All logs storage
        self.log_storage = []
        
        self.log_counter = 0
    
    def generate_log_id(self):
        self.log_counter += 1
        return f"LOG_{self.log_counter}"
    
    # Queue operations
    def enqueue_log(self, level, message, source="System"):
        log_id = self.generate_log_id()
        log = LogEntry(log_id, level, message, source)
        self.log_queue.append(log)
        return log
    
    def dequeue_log(self):
        if not self.log_queue:
            return None
        return self.log_queue.pop(0)
    
    # Stack operations
    def push_error(self, log):
        self.error_stack.append(log)
    
    def pop_error(self):
        if not self.error_stack:
            return None
        return self.error_stack.pop()
    
    def peek_error(self):
        if not self.error_stack:
            return None
        return self.error_stack[-1]
    
    # Hash Map operations
    def increment_level_count(self, level):
        self.level_counts[level] += 1
    
    # Priority Queue operations
    def add_critical_log(self, log):
        self.critical_queue.append(log)
        # Sort by timestamp (oldest first for priority)
        self.critical_queue.sort(key=lambda x: x.timestamp)
    
    def get_next_critical_log(self):
        if not self.critical_queue:
            return None
        return self.critical_queue.pop(0)
    
    # Vector operations
    def add_log_to_storage(self, log):
        self.log_storage.append(log)
    
    def get_logs_by_level(self, level):
        return [log for log in self.log_storage if log.level == level]
    
    # Binary Search - Search logs by timestamp
    def binary_search_by_timestamp(self, target_timestamp):
        sorted_logs = sorted(self.log_storage, key=lambda x: x.timestamp)
        left, right = 0, len(sorted_logs) - 1
        
        while left <= right:
            mid = (left + right) // 2
            if sorted_logs[mid].timestamp == target_timestamp:
                return sorted_logs[mid]
            elif sorted_logs[mid].timestamp < target_timestamp:
                left = mid + 1
            else:
                right = mid - 1
        return None
    
    def process_queue(self):
        processed = []
        while self.log_queue:
            log = self.dequeue_log()
            self.add_log_to_storage(log)
            self.increment_level_count(log.level)
            
            if log.level in ["ERROR", "CRITICAL"]:
                self.push_error(log)
            if log.level == "CRITICAL":
                self.add_critical_log(log)
            processed.append(log)
        return processed
    
    def get_full_state(self):
        return {
            "queue": {
                "size": len(self.log_queue),
                "items": [log.to_dict() for log in self.log_queue],
                "type": "FIFO - Real-time Processing",
                "description": "Queue processes logs in First-In-First-Out order"
            },
            "stack": {
                "size": len(self.error_stack),
                "items": [log.to_dict() for log in reversed(self.error_stack)],
                "type": "LIFO - Undo/Error Tracking",
                "description": "Stack tracks errors in Last-In-First-Out order for undo operations"
            },
            "hashmap": {
                "counts": self.level_counts,
                "type": "O(1) Level Counts",
                "description": "Hash Map provides O(1) average time complexity for level counting"
            },
            "priorityQueue": {
                "size": len(self.critical_queue),
                "items": [log.to_dict() for log in self.critical_queue],
                "type": "Priority - Critical Errors",
                "description": "Priority Queue ensures critical errors are handled first"
            },
            "vector": {
                "size": len(self.log_storage),
                "items": [log.to_dict() for log in self.log_storage],
                "type": "Dynamic Array - All Logs",
                "description": "Vector stores all logs with O(1) amortized append"
            }
        }

# Global instance
monitor = LogMonitorDSA()

# Sample log messages
SAMPLE_MESSAGES = {
    "INFO": ["Application started", "User logged in", "Data saved", "Cache refreshed", "Connection established"],
    "WARNING": ["High memory usage", "Slow query", "Disk space low", "Network latency", "Deprecated API"],
    "ERROR": ["Database connection failed", "File not found", "Invalid input", "Service timeout", "Auth failed"],
    "CRITICAL": ["System crash", "Data corruption", "Security breach", "Service down", "Data loss"]
}

class LogMonitorHandler(BaseHTTPRequestHandler):
    def do_GET(self):
        parsed_path = urlparse(self.path)
        path = parsed_path.path
        
        # API endpoints
        if path == '/api/state':
            self.send_json_response(monitor.get_full_state())
        
        elif path == '/api/generate':
            # Generate random logs
            count = int(parse_qs(parsed_path.query).get('count', [5])[0])
            generated = []
            for _ in range(count):
                level = random.choice(["INFO", "WARNING", "ERROR", "CRITICAL"])
                message = random.choice(SAMPLE_MESSAGES[level])
                log = monitor.enqueue_log(level, message)
                generated.append(log.to_dict())
            self.send_json_response({"generated": generated, "count": count})
        
        elif path == '/api/process':
            processed = monitor.process_queue()
            self.send_json_response({
                "processed": [log.to_dict() for log in processed],
                "count": len(processed)
            })
        
        elif path == '/api/undo':
            error = monitor.pop_error()
            if error:
                self.send_json_response({"undone": error.to_dict(), "success": True})
            else:
                self.send_json_response({"error": "No errors to undo", "success": False})
        
        elif path == '/api/clear':
            monitor.__init__()
            self.send_json_response({"success": True, "message": "All data structures cleared"})
        
        elif path == '/api/search':
            query_params = parse_qs(parsed_path.query)
            level = query_params.get('level', [None])[0]
            if level:
                logs = monitor.get_logs_by_level(level)
                self.send_json_response({"level": level, "logs": [log.to_dict() for log in logs]})
            else:
                self.send_json_response({"logs": [log.to_dict() for log in monitor.log_storage]})
        
        # Static files
        elif path == '/' or path == '/index.html':
            self.serve_file('../frontend/index.html', 'text/html')
        elif path == '/styles.css':
            self.serve_file('../frontend/styles.css', 'text/css')
        elif path == '/app.js':
            self.serve_file('../frontend/app.js', 'application/javascript')
        else:
            self.send_error(404)
    
    def do_POST(self):
        parsed_path = urlparse(self.path)
        path = parsed_path.path
        
        if path == '/api/log':
            content_length = int(self.headers['Content-Length'])
            post_data = self.rfile.read(content_length)
            data = json.loads(post_data.decode('utf-8'))
            
            level = data.get('level', 'INFO')
            message = data.get('message', 'No message')
            source = data.get('source', 'User')
            
            log = monitor.enqueue_log(level, message, source)
            self.send_json_response({"success": True, "log": log.to_dict()})
        else:
            self.send_error(404)
    
    def send_json_response(self, data):
        self.send_response(200)
        self.send_header('Content-Type', 'application/json')
        self.send_header('Access-Control-Allow-Origin', '*')
        self.end_headers()
        self.wfile.write(json.dumps(data, indent=2).encode())
    
    def serve_file(self, filepath, content_type):
        try:
            full_path = os.path.join(os.path.dirname(__file__), filepath)
            with open(full_path, 'r', encoding='utf-8') as f:
                content = f.read()
            self.send_response(200)
            self.send_header('Content-Type', content_type)
            self.end_headers()
            self.wfile.write(content.encode())
        except FileNotFoundError:
            self.send_error(404)
    
    def log_message(self, format, *args):
        # Suppress default logging
        pass

def run_server(port=8081):
    server = HTTPServer(('localhost', port), LogMonitorHandler)
    print(f"\n{'='*60}")
    print(f"  DSA Log Monitoring System Server")
    print(f"{'='*60}")
    print(f"  Server running at: http://localhost:{port}")
    print(f"  API endpoints:")
    print(f"    GET  /api/state     - Get all DSA states")
    print(f"    GET  /api/generate  - Generate random logs")
    print(f"    GET  /api/process   - Process queue")
    print(f"    GET  /api/undo      - Undo last error")
    print(f"    GET  /api/clear     - Clear all data")
    print(f"    GET  /api/search    - Search logs")
    print(f"    POST /api/log       - Add custom log")
    print(f"{'='*60}\n")
    server.serve_forever()

if __name__ == '__main__':
    run_server()
