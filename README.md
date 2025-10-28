# 🏛️ ESP32 Smart Library Dashboard

A complete Arduino sketch for ESP32 that hosts a modern, real-time seat monitoring dashboard for a college library.

## ✨ Features

- **2-Floor Layout**: Displays 4 tables per floor, 3 seats each
- **Color-Coded Status**:
  - 🟢 **Green**: All seats vacant
  - 🟠 **Orange**: Partially occupied (1-2 seats)
  - 🔴 **Red**: All seats occupied
- **Auto-Refresh**: Updates every 5 seconds automatically
- **Modern UI**: Responsive, mobile-friendly design with smooth animations
- **Real-time Data**: JSON API endpoint for seat status
- **WiFi-Enabled**: Access from any device on the network

## 📋 Requirements

### Hardware
- ESP32 Development Board
- USB cable for programming
- WiFi network

### Software
- Arduino IDE (1.8.x or 2.x)
- ESP32 Board Support Package

## 🚀 Installation

### 1. Install Arduino IDE
Download from [arduino.cc](https://www.arduino.cc/en/software)

### 2. Add ESP32 Board Support
1. Open Arduino IDE
2. Go to **File → Preferences**
3. Add this URL to "Additional Board Manager URLs":
   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```
4. Go to **Tools → Board → Boards Manager**
5. Search for "ESP32" and install "esp32 by Espressif Systems"

### 3. Configure WiFi
Open `ESP32_Library_Dashboard.ino` and edit these lines:

```cpp
const char* ssid = "YOUR_WIFI_SSID";        // Your WiFi name
const char* password = "YOUR_WIFI_PASSWORD"; // Your WiFi password
```

### 4. Upload to ESP32
1. Connect ESP32 via USB
2. Select **Tools → Board → ESP32 Dev Module** (or your specific board)
3. Select the correct **Port** under **Tools → Port**
4. Click **Upload** button (→)

### 5. Access Dashboard
1. Open **Serial Monitor** (Tools → Serial Monitor, 115200 baud)
2. Note the IP address displayed (e.g., `192.168.1.100`)
3. Open browser and visit: `http://192.168.1.100`

## 📡 API Endpoints

### GET `/`
Returns the main HTML dashboard page

### GET `/data`
Returns JSON with current seat status:

```json
{
  "floor1": [
    {"table":1,"occupied":2,"vacant":1},
    {"table":2,"occupied":1,"vacant":2},
    {"table":3,"occupied":3,"vacant":0},
    {"table":4,"occupied":0,"vacant":3}
  ],
  "floor2": [
    {"table":1,"occupied":1,"vacant":2},
    {"table":2,"occupied":3,"vacant":0},
    {"table":3,"occupied":0,"vacant":3},
    {"table":4,"occupied":2,"vacant":1}
  ]
}
```

## 🔧 Customization

### Change Number of Tables
Edit the array sizes in `handleData()`:
```cpp
TableData floor1[4];  // Change 4 to your number
TableData floor2[4];
```

### Change Seats Per Table
Modify the random generation:
```cpp
tables[i].occupied = random(0, 6); // For 5 seats (0-5)
tables[i].vacant = 5 - tables[i].occupied;
```

### Adjust Refresh Rate
In the HTML section, change:
```javascript
setInterval(fetchData, 5000); // 5000ms = 5 seconds
```

### Add Real Sensors
Replace the `generateRandomData()` function with actual sensor readings:
```cpp
void generateRandomData(TableData tables[], int count) {
    // Replace with sensor code
    tables[0].occupied = readSensorTable1();
    tables[0].vacant = 3 - tables[0].occupied;
    // ... etc
}
```

## 🎨 Dashboard Preview

The dashboard features:
- **Gradient purple background**
- **White cards** for each floor
- **Circular status indicators** with color gradients
- **Hover animations** on table cards
- **Smooth transitions** on data updates
- **Responsive grid layout** for mobile devices

## 🐛 Troubleshooting

### WiFi Won't Connect
- Verify SSID and password are correct
- Check if WiFi is 2.4GHz (ESP32 doesn't support 5GHz)
- Ensure WiFi network is available

### Can't Upload Code
- Check USB cable connection
- Try different USB port
- Press and hold BOOT button during upload
- Select correct board and port in Tools menu

### Dashboard Not Loading
- Check Serial Monitor for IP address
- Ensure device is on same WiFi network
- Try accessing `http://[IP-ADDRESS]/data` directly
- Clear browser cache

### Data Not Updating
- Check browser console (F12) for errors
- Verify `/data` endpoint returns valid JSON
- Check Serial Monitor for ESP32 errors

## 📝 Next Steps

1. **Add Real Sensors**: Integrate IR sensors, pressure sensors, or cameras
2. **Database Logging**: Store historical data for analytics
3. **User Authentication**: Add login for admin features
4. **Mobile App**: Create native app using the JSON API
5. **Notifications**: Alert when seats become available
6. **Booking System**: Allow users to reserve seats

## 📄 License

Free to use and modify for educational and commercial purposes.

## 🤝 Support

For issues or questions, check the Serial Monitor output for debugging information.

---

**Made with ❤️ for Smart Campus Solutions**
