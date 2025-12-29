// Sensor data
let sensorData = {
    temperature: 0,
    humidity: 0,
    pressure: 0,
    h2s: 0,
    odor: 0,
    pm1_0: 0,
    pm2_5: 0,
    pm10: 0,
    co2: 0
};

let isConnected = false;

document.addEventListener('DOMContentLoaded', () => {
    updateClock();
    setInterval(updateClock, 1000);
    fetchSensorData();
    setInterval(fetchSensorData, 3000);
});

// ============== UPDATE DISPLAY ==============
function updateDisplay() {
    document.getElementById('temp').textContent = sensorData.temperature.toFixed(1);
    document.getElementById('humidity').textContent = sensorData.humidity.toFixed(1);
    document.getElementById('pressure').textContent = sensorData.pressure.toFixed(1);
    document.getElementById('h2s').textContent = sensorData.h2s.toFixed(2);
    document.getElementById('odor').textContent = sensorData.odor.toFixed(2);
    document.getElementById('pm1_0').textContent = sensorData.pm1_0.toFixed(0);
    document.getElementById('pm2_5').textContent = sensorData.pm2_5.toFixed(0);
    document.getElementById('pm10').textContent = sensorData.pm10.toFixed(0);
    document.getElementById('co2').textContent = Math.round(sensorData.co2);
}

// ============== CONNECTION STATUS ==============
function setConnectionStatus(connected) {
    isConnected = connected;
    const statusDot = document.getElementById('connectionStatus');
    const statusText = document.getElementById('connectionText');
    
    if (connected) {
        statusDot.classList.remove('disconnected');
        statusDot.classList.add('connected');
        statusText.textContent = 'Connected';
    } else {
        statusDot.classList.remove('connected');
        statusDot.classList.add('disconnected');
        statusText.textContent = 'Disconnected';
    }
}

// ============== CLOCK UPDATE ==============
function updateClock() {
    const now = new Date();
    const timeString = now.toLocaleTimeString('en-US', { 
        hour12: false, hour: '2-digit', minute: '2-digit', second: '2-digit'
    });
    document.getElementById('lastUpdate').textContent = timeString;
}

// ============== SENSOR DATA FETCHING ==============
function fetchSensorData() {
    const apiUrl = 'http://localhost:8888/api/sensors';
    
    fetch(apiUrl, { mode: 'cors', method: 'GET' })
        .then(response => response.json())
        .then(data => {
            // Map the incoming data to our sensor structure
            sensorData.temperature = data.temperature || 0;
            sensorData.humidity = data.humidity || 0;
            sensorData.pressure = data.pressure || 0;
            sensorData.h2s = data.h2s || 0;
            sensorData.odor = data.odor || 0;
            sensorData.pm1_0 = data.pm1_0 || 0;
            sensorData.pm2_5 = data.pm2_5 || 0;
            sensorData.pm10 = data.pm10 || 0;
            sensorData.co2 = data.co2 || 0;
            
            setConnectionStatus(data.connected || false);
            updateDisplay();
        })
        .catch(error => {
            console.error('Failed to fetch sensor data:', error);
            setConnectionStatus(false);
        });
}
