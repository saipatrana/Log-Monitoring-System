/**
 * DSA Log Monitor - Frontend Application
 * Interactive visualization of Data Structures in action
 */

const API_BASE = 'http://localhost:8080';

// State
let isConnected = false;
let autoRefresh = null;

// DOM Elements
const elements = {
    statusDot: document.getElementById('statusDot'),
    statusText: document.getElementById('statusText'),
    queueSize: document.getElementById('queueSize'),
    stackSize: document.getElementById('stackSize'),
    pqSize: document.getElementById('pqSize'),
    vectorSize: document.getElementById('vectorSize'),
    queueViz: document.getElementById('queueViz'),
    stackViz: document.getElementById('stackViz'),
    pqViz: document.getElementById('pqViz'),
    vectorViz: document.getElementById('vectorViz'),
    hashmapViz: document.getElementById('hashmapViz'),
    logContainer: document.getElementById('logContainer'),
    searchResults: document.getElementById('searchResults'),
    logLevel: document.getElementById('logLevel'),
    logMessage: document.getElementById('logMessage'),
    searchLevel: document.getElementById('searchLevel')
};

// Initialize Matrix Background
function initMatrixBg() {
    const canvas = document.createElement('canvas');
    const ctx = canvas.getContext('2d');
    const container = document.getElementById('matrixBg');
    
    canvas.width = window.innerWidth;
    canvas.height = window.innerHeight;
    container.appendChild(canvas);
    
    const chars = '01アイウエオカキクケコサシスセソタチツテトナニヌネノハヒフヘホマミムメモヤユヨラリルレロワヲン';
    const fontSize = 14;
    const columns = canvas.width / fontSize;
    const drops = Array(Math.floor(columns)).fill(1);
    
    function draw() {
        ctx.fillStyle = 'rgba(10, 10, 15, 0.05)';
        ctx.fillRect(0, 0, canvas.width, canvas.height);
        
        ctx.fillStyle = '#6366f1';
        ctx.font = `${fontSize}px monospace`;
        
        drops.forEach((drop, i) => {
            const char = chars[Math.floor(Math.random() * chars.length)];
            ctx.fillText(char, i * fontSize, drop * fontSize);
            
            if (drop * fontSize > canvas.height && Math.random() > 0.975) {
                drops[i] = 0;
            }
            drops[i]++;
        });
    }
    
    setInterval(draw, 50);
    
    window.addEventListener('resize', () => {
        canvas.width = window.innerWidth;
        canvas.height = window.innerHeight;
    });
}

// API Functions
async function fetchAPI(endpoint, options = {}) {
    try {
        const response = await fetch(`${API_BASE}${endpoint}`, {
            ...options,
            headers: {
                'Content-Type': 'application/json',
                ...options.headers
            }
        });
        
        if (!response.ok) throw new Error(`HTTP ${response.status}`);
        return await response.json();
    } catch (error) {
        console.error('API Error:', error);
        showConnectionStatus(false);
        return null;
    }
}

async function getState() {
    return await fetchAPI('/api/state');
}

async function generateLogs(count = 5) {
    showLoading();
    const result = await fetchAPI(`/api/generate?count=${count}`);
    if (result) {
        addToLogStream(`Generated ${result.count} random logs`, 'info');
        result.generated.forEach(log => addToLogStream(log.message, log.level.toLowerCase()));
        await refreshState();
    }
    hideLoading();
}

async function processQueue() {
    showLoading();
    const result = await fetchAPI('/api/process');;
    if (result) {
        addToLogStream(`Processed ${result.count} logs from queue`, 'success');
        await refreshState();
    }
    hideLoading();
}

async function undoError() {
    const result = await fetchAPI('/api/undo');
    if (result) {
        if (result.success) {
            addToLogStream(`Undid error: ${result.undone.message}`, 'warning');
        } else {
            addToLogStream(result.error, 'info');
        }
        await refreshState();
    }
}

async function clearAll() {
    if (!confirm('Clear all data structures?')) return;
    const result = await fetchAPI('/api/clear');
    if (result) {
        addToLogStream('All data structures cleared', 'info');
        await refreshState();
    }
}

async function addCustomLog() {
    const level = elements.logLevel.value;
    const message = elements.logMessage.value.trim();
    
    if (!message) {
        alert('Please enter a log message');
        return;
    }
    
    const result = await fetchAPI('/api/log', {
        method: 'POST',
        body: JSON.stringify({ level, message, source: 'User' })
    });
    
    if (result) {
        addToLogStream(`Added custom log: ${message}`, level.toLowerCase());
        elements.logMessage.value = '';
        await refreshState();
    }
}

async function searchLogs() {
    const level = elements.searchLevel.value;
    const endpoint = level ? `/api/search?level=${level}` : '/api/search';
    const result = await fetchAPI(endpoint);
    
    if (result) {
        displaySearchResults(result.logs, level);
    }
}

// UI Update Functions
function showConnectionStatus(connected) {
    isConnected = connected;
    elements.statusDot.classList.toggle('connected', connected);
    elements.statusText.textContent = connected ? 'Connected' : 'Disconnected';
}

function showLoading() {
    document.body.style.cursor = 'wait';
}

function hideLoading() {
    document.body.style.cursor = 'default';
}

function addToLogStream(message, type = 'info') {
    const entry = document.createElement('div');
    entry.className = `log-entry ${type}`;
    
    const time = new Date().toLocaleTimeString();
    const levelClass = type.toUpperCase();
    
    entry.innerHTML = `
        <span class="log-time">${time}</span>
        <span class="log-level">${levelClass}</span>
        <span class="log-message">${message}</span>
    `;
    
    elements.logContainer.insertBefore(entry, elements.logContainer.firstChild);
    
    // Keep only last 50 logs
    while (elements.logContainer.children.length > 50) {
        elements.logContainer.removeChild(elements.logContainer.lastChild);
    }
}

function updateQueue(queue) {
    elements.queueSize.textContent = queue.size;
    elements.queueViz.innerHTML = '';
    
    if (queue.items.length === 0) {
        elements.queueViz.innerHTML = '<div class="empty-state">Queue is empty</div>';
        return;
    }
    
    queue.items.forEach(item => {
        const div = document.createElement('div');
        div.className = 'queue-item';
        div.textContent = item.id;
        div.title = `${item.level}: ${item.message}`;
        elements.queueViz.appendChild(div);
    });
}

function updateStack(stack) {
    elements.stackSize.textContent = stack.size;
    elements.stackViz.innerHTML = '';
    
    if (stack.items.length === 0) {
        elements.stackViz.innerHTML = '<div class="empty-state">Stack is empty</div>';
        return;
    }
    
    stack.items.forEach(item => {
        const div = document.createElement('div');
        div.className = 'stack-item';
        div.textContent = item.id;
        div.title = `${item.level}: ${item.message}`;
        elements.stackViz.appendChild(div);
    });
}

function updateHashMap(hashmap) {
    const counts = hashmap.counts;
    const max = Math.max(...Object.values(counts), 1);
    
    document.getElementById('infoCount').textContent = counts.INFO;
    document.getElementById('warningCount').textContent = counts.WARNING;
    document.getElementById('errorCount').textContent = counts.ERROR;
    document.getElementById('criticalCount').textContent = counts.CRITICAL;
    
    document.getElementById('infoBar').style.width = `${(counts.INFO / max) * 100}%`;
    document.getElementById('warningBar').style.width = `${(counts.WARNING / max) * 100}%`;
    document.getElementById('errorBar').style.width = `${(counts.ERROR / max) * 100}%`;
    document.getElementById('criticalBar').style.width = `${(counts.CRITICAL / max) * 100}%`;
}

function updatePriorityQueue(pq) {
    elements.pqSize.textContent = pq.size;
    elements.pqViz.innerHTML = '';
    
    if (pq.items.length === 0) {
        elements.pqViz.innerHTML = '<div class="empty-state">No critical logs</div>';
        return;
    }
    
    pq.items.forEach(item => {
        const div = document.createElement('div');
        div.className = 'pq-item';
        div.textContent = item.id;
        div.title = `${item.level}: ${item.message}`;
        elements.pqViz.appendChild(div);
    });
}

function updateVector(vector) {
    elements.vectorSize.textContent = vector.size;
    elements.vectorViz.innerHTML = '';
    
    if (vector.items.length === 0) {
        elements.vectorViz.innerHTML = '<div class="empty-state">No logs stored</div>';
        return;
    }
    
    // Show only last 20 items to prevent overflow
    const itemsToShow = vector.items.slice(-20);
    itemsToShow.forEach(item => {
        const div = document.createElement('div');
        div.className = 'vector-item';
        div.textContent = item.id.split('_')[1];
        div.title = `${item.level}: ${item.message}`;
        elements.vectorViz.appendChild(div);
    });
    
    if (vector.items.length > 20) {
        const more = document.createElement('div');
        more.className = 'vector-item';
        more.style.opacity = '0.5';
        more.textContent = `+${vector.items.length - 20}`;
        elements.vectorViz.appendChild(more);
    }
}

function displaySearchResults(logs, level) {
    elements.searchResults.innerHTML = '';
    
    if (logs.length === 0) {
        elements.searchResults.innerHTML = '<div class="empty-state">No logs found</div>';
        return;
    }
    
    const header = document.createElement('div');
    header.style.cssText = 'font-size: 0.75rem; color: var(--text-muted); margin-bottom: 0.5rem;';
    header.textContent = `Found ${logs.length} log${logs.length !== 1 ? 's' : ''}${level ? ` with level ${level}` : ''}`;
    elements.searchResults.appendChild(header);
    
    logs.forEach(log => {
        const div = document.createElement('div');
        div.className = 'search-result-item';
        div.innerHTML = `
            <span class="log-level ${log.level.toLowerCase()}">${log.level}</span>
            <span>${log.message}</span>
        `;
        elements.searchResults.appendChild(div);
    });
}

async function refreshState() {
    const state = await getState();
    if (state) {
        showConnectionStatus(true);
        updateQueue(state.queue);
        updateStack(state.stack);
        updateHashMap(state.hashmap);
        updatePriorityQueue(state.priorityQueue);
        updateVector(state.vector);
    }
}

// Event Listeners
document.addEventListener('DOMContentLoaded', () => {
    initMatrixBg();
    refreshState();
    
    // Auto refresh every 2 seconds
    autoRefresh = setInterval(refreshState, 2000);
    
    // Enter key for custom log
    elements.logMessage.addEventListener('keypress', (e) => {
        if (e.key === 'Enter') addCustomLog();
    });
});

// Cleanup on page unload
window.addEventListener('beforeunload', () => {
    if (autoRefresh) clearInterval(autoRefresh);
});
