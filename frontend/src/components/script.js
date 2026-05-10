const API_BASE_URL = 'http://localhost:8000/api';

async function fetchStatus() {
    try {
        const response = await fetch(`${API_BASE_URL}/status`);
        const data = await response.json();
        updateUI(data);
    } catch (error) {
        console.error('Error fetching status:', error);
    }
}

function updateUI(data) {
    const lockEl = document.getElementById('lock-status');
    const sensorEl = document.getElementById('door-sensor');

    // Update Lock Status
    lockEl.textContent = data.status;
    lockEl.className = 'status-indicator';
    if (data.status === 'LOCKED') lockEl.classList.add('danger');
    else if (data.status === 'UNLOCKED') lockEl.classList.add('success');
    else lockEl.classList.add('unknown');

    // Update Sensor Status
    sensorEl.textContent = data.sensor;
    sensorEl.className = 'status-indicator';
    if (data.sensor === 'CLOSED') sensorEl.classList.add('success');
    else if (data.sensor === 'OPEN') sensorEl.classList.add('warning');
    else sensorEl.classList.add('unknown');
}

async function sendCommand(action) {
    try {
        const response = await fetch(`${API_BASE_URL}/command`, {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json',
            },
            body: JSON.stringify({ action })
        });
        
        if (response.ok) {
            // Optimistically update or wait for next poll
            fetchStatus();
        } else {
            console.error('Failed to send command');
            alert('Failed to send command. Is backend running?');
        }
    } catch (error) {
        console.error('Error sending command:', error);
        alert('Network error. Backend might not be reachable.');
    }
}

// Poll for status every 2 seconds
setInterval(fetchStatus, 2000);

// Initial fetch
fetchStatus();
