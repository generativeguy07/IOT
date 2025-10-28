/*
 * ESP32 Smart Library Dashboard
 * Displays real-time seat occupancy for a 2-floor college library
 * Each floor has 4 tables with 3 seats each
 * 
 * Features:
 * - Modern web dashboard with color-coded status
 * - Auto-refresh every 5 seconds
 * - Mobile-friendly responsive design
 * - Simulated seat data (ready for sensor integration)
 */

#include <WiFi.h>
#include <WebServer.h>

// ========== WiFi Configuration ==========
const char* ssid = "Realme";        // Change this to your WiFi name
const char* password = "abcd1234"; // Change this to your WiFi password

// ========== FSR Sensor Configuration ==========
const int FSR_PIN = 26;           // GPIO pin for FSR sensor (analog input)
const int FSR_THRESHOLD = 50;    // Threshold value to detect seat occupied (adjust based on your FSR)

// ========== Web Server ==========
WebServer server(80);

// ========== HTML Page (Embedded) ==========
const char htmlPage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Library Seat Availability</title>
    <style>
        * {
            margin: 0;
            padding: 0;
            box-sizing: border-box;
        }
        
        body {
            font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, Oxygen, Ubuntu, sans-serif;
            background: #f5f5f5;
            color: #333;
            padding: 20px;
        }
        
        .container {
            max-width: 1400px;
            margin: 0 auto;
            background: white;
            border-radius: 8px;
            box-shadow: 0 2px 8px rgba(0,0,0,0.1);
            overflow: hidden;
        }
        
        header {
            background: #2c3e50;
            color: white;
            padding: 20px 30px;
            border-bottom: 3px solid #34495e;
        }
        
        header h1 {
            font-size: 1.8em;
            font-weight: 600;
            margin-bottom: 5px;
        }
        
        header p {
            font-size: 0.95em;
            opacity: 0.85;
        }
        
        .floor-tabs {
            display: flex;
            background: #ecf0f1;
            border-bottom: 1px solid #bdc3c7;
        }
        
        .tab {
            flex: 1;
            padding: 15px;
            text-align: center;
            cursor: pointer;
            font-weight: 500;
            transition: all 0.3s;
            border-bottom: 3px solid transparent;
        }
        
        .tab:hover {
            background: #d5dbdb;
        }
        
        .tab.active {
            background: white;
            border-bottom: 3px solid #3498db;
            color: #3498db;
        }
        
        .floor-content {
            display: none;
            padding: 30px;
        }
        
        .floor-content.active {
            display: block;
        }
        
        .floor-map {
            background: #fafafa;
            border: 2px solid #e0e0e0;
            border-radius: 8px;
            padding: 40px;
            position: relative;
            margin-bottom: 30px;
        }
        
        .floor-title {
            position: absolute;
            top: 10px;
            left: 50%;
            transform: translateX(-50%);
            font-size: 1.2em;
            font-weight: 600;
            color: #7f8c8d;
        }
        
        .map-grid {
            display: grid;
            grid-template-columns: repeat(3, 1fr);
            gap: 30px;
            max-width: 900px;
            margin: 0 auto;
            position: relative;
            min-height: 400px;
        }
        
        .table-spot {
            position: relative;
            padding: 20px;
            background: white;
            border: 2px solid #e0e0e0;
            border-radius: 8px;
            text-align: center;
            transition: all 0.3s;
        }
        
        .table-spot.active:hover {
            transform: translateY(-3px);
            box-shadow: 0 4px 12px rgba(0,0,0,0.1);
        }
        
        .table-spot.disabled {
            background: #f8f9fa;
            border-color: #dee2e6;
            opacity: 0.6;
        }
        
        .status-indicator {
            width: 60px;
            height: 60px;
            border-radius: 50%;
            margin: 0 auto 12px;
            display: flex;
            align-items: center;
            justify-content: center;
            font-size: 1.5em;
            font-weight: 600;
            transition: all 0.4s;
        }
        
        .status-available {
            background: #27ae60;
            color: white;
        }
        
        .status-partial {
            background: #f39c12;
            color: white;
        }
        
        .status-full {
            background: #e74c3c;
            color: white;
        }
        
        .status-disabled {
            background: #95a5a6;
            color: white;
        }
        
        .table-label {
            font-weight: 600;
            font-size: 1.1em;
            margin-bottom: 8px;
            color: #2c3e50;
        }
        
        .table-spot.disabled .table-label {
            color: #95a5a6;
        }
        
        .seat-count {
            font-size: 0.9em;
            color: #7f8c8d;
            margin-top: 5px;
        }
        
        .seat-count span {
            display: inline-block;
            margin: 0 5px;
        }
        
        .architectural-elements {
            position: absolute;
            font-size: 0.85em;
            color: #95a5a6;
            font-weight: 500;
        }
        
        .arch-element {
            position: absolute;
            background: #e8e8e8;
            border: 1px solid #bdc3c7;
            display: flex;
            align-items: center;
            justify-content: center;
            font-size: 0.75em;
            color: #7f8c8d;
            font-weight: 500;
        }
        
        .stairs {
            right: 20px;
            top: 50%;
            transform: translateY(-50%);
        }
        
        .reception {
            left: 50%;
            bottom: 20px;
            transform: translateX(-50%);
        }
        
        .desk-element {
            width: 80px;
            height: 40px;
            border-radius: 4px;
        }
        
        .column-element {
            width: 30px;
            height: 30px;
            border-radius: 50%;
            background: #d5d8dc;
        }
        
        .stairs-visual {
            width: 60px;
            height: 80px;
            border-radius: 4px;
            background: repeating-linear-gradient(
                0deg,
                #d5d8dc,
                #d5d8dc 8px,
                #bdc3c7 8px,
                #bdc3c7 16px
            );
        }
        
        .door-element {
            width: 50px;
            height: 15px;
            border-radius: 3px;
            background: #95a5a6;
        }
        
        .legend {
            display: flex;
            justify-content: center;
            gap: 30px;
            padding: 20px;
            background: #f8f9fa;
            border-radius: 8px;
            flex-wrap: wrap;
        }
        
        .legend-item {
            display: flex;
            align-items: center;
            gap: 10px;
        }
        
        .legend-color {
            width: 30px;
            height: 30px;
            border-radius: 50%;
        }
        
        .legend-text {
            font-size: 0.9em;
            color: #555;
        }
        
        .last-update {
            text-align: center;
            padding: 15px;
            color: #7f8c8d;
            font-size: 0.85em;
            border-top: 1px solid #ecf0f1;
        }
        
        @keyframes pulse {
            0%, 100% { transform: scale(1); }
            50% { transform: scale(1.08); }
        }
        
        .updating .status-indicator {
            animation: pulse 0.5s ease-in-out;
        }
        
        @media (max-width: 768px) {
            .map-grid {
                grid-template-columns: 1fr;
                gap: 20px;
            }
            
            .floor-map {
                padding: 20px;
            }
            
            header h1 {
                font-size: 1.4em;
            }
        }
    </style>
</head>
<body>
    <div class="container">
        <header>
            <h1>Library Seat Availability</h1>
            <p>Real-time seat monitoring system</p>
        </header>
        
        <div class="floor-tabs">
            <div class="tab active" onclick="switchFloor(1)">Floor 1</div>
            <div class="tab" onclick="switchFloor(2)">Floor 2</div>
        </div>
        
        <div id="floor1" class="floor-content active">
            <div class="floor-map">
                <div class="floor-title">FLOOR 1</div>
                <div class="map-grid" id="floor1-grid">
                    <div class="loading">Loading...</div>
                </div>
                <!-- Architectural Elements -->
                <div class="arch-element stairs-visual" style="right: 30px; top: 50%; transform: translateY(-50%);">STAIRS</div>
                <div class="arch-element desk-element" style="left: 50%; bottom: 30px; transform: translateX(-50%);">RECEPTION</div>
                <div class="arch-element column-element" style="left: 15%; top: 20%;"></div>
                <div class="arch-element column-element" style="right: 15%; top: 20%;"></div>
                <div class="arch-element column-element" style="left: 15%; bottom: 25%;"></div>
                <div class="arch-element column-element" style="right: 15%; bottom: 25%;"></div>
                <div class="arch-element door-element" style="left: 20px; top: 50%; transform: translateY(-50%);"></div>
            </div>
            <div class="legend">
                <div class="legend-item">
                    <div class="legend-color status-available"></div>
                    <span class="legend-text">All Seats Available</span>
                </div>
                <div class="legend-item">
                    <div class="legend-color status-partial"></div>
                    <span class="legend-text">Partially Occupied</span>
                </div>
                <div class="legend-item">
                    <div class="legend-color status-full"></div>
                    <span class="legend-text">Fully Occupied</span>
                </div>
                <div class="legend-item">
                    <div class="legend-color status-disabled"></div>
                    <span class="legend-text">Not Available</span>
                </div>
            </div>
        </div>
        
        <div id="floor2" class="floor-content">
            <div class="floor-map">
                <div class="floor-title">FLOOR 2</div>
                <div class="map-grid" id="floor2-grid" style="grid-template-columns: repeat(3, 1fr);">
                    <div class="loading">Loading...</div>
                </div>
                <!-- Architectural Elements -->
                <div class="arch-element stairs-visual" style="right: 30px; top: 50%; transform: translateY(-50%);">STAIRS</div>
                <div class="arch-element desk-element" style="right: 30px; top: 15%;">COMPUTER LAB</div>
                <div class="arch-element desk-element" style="left: 30px; top: 40%;">QUIET STUDY</div>
                <div class="arch-element desk-element" style="right: 30px; bottom: 15%;">BREAK ROOM</div>
                <div class="arch-element column-element" style="left: 15%; top: 20%;"></div>
                <div class="arch-element column-element" style="right: 45%; top: 20%;"></div>
                <div class="arch-element column-element" style="left: 15%; bottom: 25%;"></div>
                <div class="arch-element column-element" style="right: 45%; bottom: 25%;"></div>
            </div>
            <div class="legend">
                <div class="legend-item">
                    <div class="legend-color status-available"></div>
                    <span class="legend-text">All Seats Available</span>
                </div>
                <div class="legend-item">
                    <div class="legend-color status-partial"></div>
                    <span class="legend-text">Partially Occupied</span>
                </div>
                <div class="legend-item">
                    <div class="legend-color status-full"></div>
                    <span class="legend-text">Fully Occupied</span>
                </div>
                <div class="legend-item">
                    <div class="legend-color status-disabled"></div>
                    <span class="legend-text">Not Available</span>
                </div>
            </div>
        </div>
        
        <div class="last-update">
            Last updated: <span id="lastUpdate">Never</span>
        </div>
    </div>

    <script>
        let currentFloor = 1;
        
        function switchFloor(floor) {
            currentFloor = floor;
            document.querySelectorAll('.tab').forEach(tab => tab.classList.remove('active'));
            document.querySelectorAll('.floor-content').forEach(content => content.classList.remove('active'));
            
            document.querySelectorAll('.tab')[floor - 1].classList.add('active');
            document.getElementById('floor' + floor).classList.add('active');
        }
        
        function getStatusClass(occupied, vacant, disabled) {
            if (disabled) return 'status-disabled';
            const total = occupied + vacant;
            if (total === 0) return 'status-disabled';
            if (occupied <= 1) return 'status-available';  // Green for 0-1 occupied
            if (occupied === 2) return 'status-partial';   // Orange for 2 occupied
            if (occupied >= 3) return 'status-full';       // Red for 3 occupied
            return 'status-available';
        }
        
        function getStatusText(occupied, vacant, disabled) {
            if (disabled) return '—';
            const total = occupied + vacant;
            if (total === 0) return '—';
            return occupied + '/' + total;
        }
        
        function createTableSpot(tableData) {
            const statusClass = getStatusClass(tableData.occupied, tableData.vacant, tableData.disabled);
            const statusText = getStatusText(tableData.occupied, tableData.vacant, tableData.disabled);
            const disabledClass = tableData.disabled ? 'disabled' : 'active';
            
            return `
                <div class="table-spot ${disabledClass} updating">
                    <div class="status-indicator ${statusClass}">
                        ${statusText}
                    </div>
                    <div class="table-label">Table ${tableData.table}</div>
                    <div class="seat-count">
                        ${tableData.disabled ? 
                            '<span style="color: #95a5a6;">Not Available</span>' : 
                            '<span>Vacant: ' + tableData.vacant + '</span> | <span>Occupied: ' + tableData.occupied + '</span>'
                        }
                    </div>
                </div>
            `;
        }
        
        async function fetchData() {
            try {
                const response = await fetch('/data');
                const data = await response.json();
                
                // Update Floor 1
                const floor1Html = data.floor1.map(table => createTableSpot(table)).join('');
                document.getElementById('floor1-grid').innerHTML = floor1Html;
                
                // Update Floor 2
                const floor2Html = data.floor2.map(table => createTableSpot(table)).join('');
                document.getElementById('floor2-grid').innerHTML = floor2Html;
                
                // Update timestamp
                const now = new Date();
                document.getElementById('lastUpdate').textContent = now.toLocaleTimeString();
                
                // Remove updating animation
                setTimeout(() => {
                    document.querySelectorAll('.updating').forEach(el => {
                        el.classList.remove('updating');
                    });
                }, 500);
                
            } catch (error) {
                console.error('Error fetching data:', error);
            }
        }
        
        // Initial fetch
        fetchData();
        
        // Auto-refresh every 2 seconds
        setInterval(fetchData, 2000);
    </script>
</body>
</html>
)rawliteral";

// ========== Seat Data Structure ==========
struct TableData {
    int table;
    int occupied;
    int vacant;
    bool disabled;
};

// Global variable to store current seat occupancy
int currentOccupiedSeats = 0;

// Function to read FSR sensor and determine seat occupancy
int readSeatOccupancy() {
    // Take multiple readings and average them for stability
    int sum = 0;
    const int numReadings = 5;
    
    for (int i = 0; i < numReadings; i++) {
        sum += analogRead(FSR_PIN);
        delay(10);
    }
    
    int fsrValue = sum / numReadings;
    
    // Debug: Print FSR value to Serial Monitor
    Serial.print("[FSR] Raw Value: ");
    Serial.print(fsrValue);
    Serial.print(" | Threshold: ");
    Serial.print(FSR_THRESHOLD);
    Serial.print(" | Status: ");
    
    // If pressure detected above threshold, seat is occupied
    if (fsrValue > FSR_THRESHOLD) {
        Serial.println("OCCUPIED");
        return 1;  // 1 seat occupied
    } else {
        Serial.println("VACANT");
        return 0;  // 0 seats occupied
    }
}

// Function to populate table data based on sensor readings
void populateTableData(TableData tables[], int count, int activeTableIndex, int totalSeats) {
    for (int i = 0; i < count; i++) {
        tables[i].table = i + 1;
        
        // Only the active table gets real sensor data
        if (i == activeTableIndex) {
            currentOccupiedSeats = readSeatOccupancy();
            tables[i].occupied = currentOccupiedSeats;
            tables[i].vacant = totalSeats - currentOccupiedSeats;
            tables[i].disabled = false;
        } else {
            tables[i].occupied = 0;
            tables[i].vacant = 0;
            tables[i].disabled = true;
        }
    }
}

// ========== HTTP Handlers ==========

// Serve the main HTML page
void handleRoot() {
    server.send_P(200, "text/html", htmlPage);
}

// Serve JSON data endpoint
void handleData() {
    Serial.println("\n[API] /data endpoint called");
    
    TableData floor1[4];
    TableData floor2[6];
    
    // Floor 1: Only Table 1 is active (index 0) with 1 seat for testing
    populateTableData(floor1, 4, 0, 1);  // 1 seat total for testing
    
    // Floor 2: All 6 tables are disabled (index -1 means none active)
    populateTableData(floor2, 6, -1, 3);
    
    Serial.print("[DATA] Table 1 - Occupied: ");
    Serial.print(floor1[0].occupied);
    Serial.print(", Vacant: ");
    Serial.println(floor1[0].vacant);
    
    // Build JSON response
    String json = "{";
    
    // Floor 1 data (4 tables)
    json += "\"floor1\":[";
    for (int i = 0; i < 4; i++) {
        json += "{\"table\":" + String(floor1[i].table);
        json += ",\"occupied\":" + String(floor1[i].occupied);
        json += ",\"vacant\":" + String(floor1[i].vacant);
        json += ",\"disabled\":" + String(floor1[i].disabled ? "true" : "false") + "}";
        if (i < 3) json += ",";
    }
    json += "],";
    
    // Floor 2 data (6 tables)
    json += "\"floor2\":[";
    for (int i = 0; i < 6; i++) {
        json += "{\"table\":" + String(floor2[i].table);
        json += ",\"occupied\":" + String(floor2[i].occupied);
        json += ",\"vacant\":" + String(floor2[i].vacant);
        json += ",\"disabled\":" + String(floor2[i].disabled ? "true" : "false") + "}";
        if (i < 5) json += ",";
    }
    json += "]";
    
    json += "}";
    
    // Debug: Print JSON response
    Serial.println("[JSON] Response: " + json.substring(0, 100) + "...");
    
    server.send(200, "application/json", json);
    Serial.println("[API] Response sent\n");
}

// Handle 404 errors
void handleNotFound() {
    server.send(404, "text/plain", "404: Not Found");
}

// ========== Setup ==========
void setup() {
    Serial.begin(115200);
    delay(1000);
    
    Serial.println("\n\n=================================");
    Serial.println("ESP32 Library Dashboard Starting");
    Serial.println("=================================\n");
    
    // Initialize FSR sensor pin
    pinMode(FSR_PIN, INPUT);
    Serial.println("FSR Sensor initialized on pin " + String(FSR_PIN));
    Serial.println("FSR Threshold: " + String(FSR_THRESHOLD));
    
    // Test FSR reading
    Serial.print("\nInitial FSR Test Reading: ");
    int testValue = analogRead(FSR_PIN);
    Serial.println(testValue);
    if (testValue == 0) {
        Serial.println("⚠️  WARNING: FSR reading is 0. Check sensor connection!");
    }
    
    // Connect to WiFi
    Serial.print("Connecting to WiFi: ");
    Serial.println(ssid);
    
    WiFi.begin(ssid, password);
    WiFi.mode(WIFI_STA);
    
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 30) {
        delay(500);
        Serial.print(".");
        attempts++;
    }
    
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\n\n✓ WiFi Connected!");
        Serial.print("IP Address: ");
        Serial.println(WiFi.localIP());
        Serial.print("Signal Strength: ");
        Serial.print(WiFi.RSSI());
        Serial.println(" dBm");
    } else {
        Serial.println("\n\n✗ WiFi Connection Failed!");
        Serial.println("Please check your SSID and password.");
        return;
    }
    
    // Configure web server routes
    server.on("/", handleRoot);
    server.on("/data", handleData);
    server.onNotFound(handleNotFound);
    
    // Start server
    server.begin();
    Serial.println("\n✓ Web Server Started");
    Serial.println("\n=================================");
    Serial.println("Dashboard Ready!");
    Serial.println("=================================");
    Serial.print("Open your browser and visit: http://");
    Serial.println(WiFi.localIP());
    Serial.println("=================================\n");
}

// ========== Main Loop ==========
void loop() {
    server.handleClient();
    
    // Optional: Print FSR value every 10 seconds for monitoring
    static unsigned long lastPrint = 0;
    if (millis() - lastPrint > 10000) {
        lastPrint = millis();
        int currentFSR = analogRead(FSR_PIN);
        Serial.println("[MONITOR] Current FSR: " + String(currentFSR));
    }
}
