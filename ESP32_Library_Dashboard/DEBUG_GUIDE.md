# ESP32 Library Dashboard - Debug Guide

## ✅ Code Improvements Made

### 1. **Enhanced FSR Reading**
- Added averaging of 5 readings for stability
- Reduces noise and false triggers
- 10ms delay between readings

### 2. **Comprehensive Debug Logging**
- `[FSR]` - FSR sensor readings with status
- `[API]` - API endpoint calls
- `[DATA]` - Table occupancy data
- `[JSON]` - JSON response preview
- `[MONITOR]` - Background FSR monitoring every 10 seconds

### 3. **Startup Diagnostics**
- Tests FSR sensor on startup
- Warns if FSR reading is 0 (disconnected sensor)
- Shows threshold value

## 🔍 How to Debug

### Step 1: Upload Code
1. Open Arduino IDE
2. Select **Tools → Board → ESP32 Dev Module**
3. Select correct **Port**
4. Click **Upload**

### Step 2: Open Serial Monitor
1. **Tools → Serial Monitor**
2. Set baud rate to **115200**
3. Watch startup sequence

### Expected Startup Output:
```
=================================
ESP32 Library Dashboard Starting
=================================

FSR Sensor initialized on pin 34
FSR Threshold: 100

Initial FSR Test Reading: 245
Connecting to WiFi: Realme
..........

✓ WiFi Connected!
IP Address: 192.168.x.x
Signal Strength: -45 dBm

✓ Web Server Started

=================================
Dashboard Ready!
=================================
Open your browser and visit: http://192.168.x.x
=================================
```

### Step 3: Monitor FSR Readings

**Every 10 seconds (background monitoring):**
```
[MONITOR] Current FSR: 234
```

**When dashboard requests data (every 5 seconds):**
```
[API] /data endpoint called
[FSR] Raw Value: 245 | Threshold: 100 | Status: OCCUPIED
[DATA] Table 1 - Occupied: 1, Vacant: 0
[JSON] Response: {"floor1":[{"table":1,"occupied":1,"vacant":0,"disabled":false},{"table":2,"occupied...
[API] Response sent
```

## 🐛 Common Issues & Solutions

### Issue 1: FSR Always Shows 0
**Symptoms:**
```
Initial FSR Test Reading: 0
⚠️  WARNING: FSR reading is 0. Check sensor connection!
```

**Solutions:**
- Check FSR is connected to GPIO 34
- Verify FSR wiring (voltage divider with 10kΩ resistor)
- Test FSR with multimeter
- Try different GPIO pin (update `FSR_PIN` in code)

### Issue 2: FSR Too Sensitive (Always Occupied)
**Symptoms:**
```
[FSR] Raw Value: 3500 | Threshold: 100 | Status: OCCUPIED
```
Even when no weight applied.

**Solutions:**
- Increase threshold: Change line 22 to higher value
```cpp
const int FSR_THRESHOLD = 500;  // Try 500, 800, or 1000
```
- Check for short circuit in wiring

### Issue 3: FSR Not Sensitive Enough (Never Occupied)
**Symptoms:**
```
[FSR] Raw Value: 50 | Threshold: 100 | Status: VACANT
```
Even when weight applied.

**Solutions:**
- Decrease threshold: Change line 22 to lower value
```cpp
const int FSR_THRESHOLD = 30;  // Try 30, 50, or 80
```
- Check FSR placement (ensure good contact)
- Verify FSR is working (test with multimeter)

### Issue 4: WiFi Won't Connect
**Symptoms:**
```
Connecting to WiFi: Realme
....................
✗ WiFi Connection Failed!
```

**Solutions:**
- Verify SSID: `"Realme"` (case-sensitive)
- Verify password: `"abcd1234"`
- Check WiFi is 2.4GHz (ESP32 doesn't support 5GHz)
- Move ESP32 closer to router

### Issue 5: Dashboard Not Loading
**Symptoms:**
- Browser shows "Can't reach this page"

**Solutions:**
- Check IP address in Serial Monitor
- Ensure device is on same WiFi network
- Try `http://192.168.x.x` (not https)
- Disable firewall temporarily
- Try different browser

### Issue 6: Data Not Updating
**Symptoms:**
- Dashboard loads but shows "Loading..."
- No updates every 5 seconds

**Solutions:**
- Check Serial Monitor for `[API] /data endpoint called`
- Open browser console (F12) for JavaScript errors
- Verify `/data` endpoint: Visit `http://192.168.x.x/data` directly
- Should show JSON like: `{"floor1":[...],"floor2":[...]}`

## 📊 Calibration Process

### Step 1: Find Baseline (No Weight)
1. Upload code with threshold = 100
2. Watch Serial Monitor
3. Note FSR value with no weight: e.g., `[MONITOR] Current FSR: 245`

### Step 2: Find Occupied Value (With Weight)
1. Place weight on FSR
2. Note FSR value: e.g., `[FSR] Raw Value: 2500`

### Step 3: Set Threshold
Set threshold to midpoint between baseline and occupied:
```
Baseline: 245
Occupied: 2500
Threshold: (245 + 2500) / 2 = 1372

Update line 22:
const int FSR_THRESHOLD = 1372;
```

### Step 4: Test
1. Re-upload code
2. Test with and without weight
3. Verify status changes correctly

## 🔧 Hardware Setup

### Recommended FSR Wiring (Voltage Divider):
```
3.3V ----[FSR]----+----[10kΩ]---- GND
                  |
                GPIO 34
```

### Alternative (Direct Connection):
```
3.3V ----[FSR]---- GPIO 34
GPIO 34 ----[10kΩ]---- GND
```

## 📝 Testing Checklist

- [ ] Code uploads without errors
- [ ] Serial Monitor shows startup sequence
- [ ] WiFi connects successfully
- [ ] IP address displayed
- [ ] Dashboard loads in browser
- [ ] FSR readings appear in Serial Monitor
- [ ] FSR value changes when weight applied
- [ ] Table 1 shows green circle (0/1 or 1/1)
- [ ] Other tables show grey (Not Available)
- [ ] Dashboard updates every 5 seconds
- [ ] Background monitoring prints every 10 seconds

## 🎯 Expected Behavior

### No Weight on FSR:
- Serial: `[FSR] Raw Value: 245 | Threshold: 100 | Status: VACANT`
- Dashboard: Green circle showing "0/1"
- Text: "Vacant: 1 | Occupied: 0"

### Weight on FSR:
- Serial: `[FSR] Raw Value: 2500 | Threshold: 100 | Status: OCCUPIED`
- Dashboard: Green circle showing "1/1"
- Text: "Vacant: 0 | Occupied: 1"

## 🚨 Critical Checks

1. **Only 1 seat configured** - Table 1 should never show more than "1/1"
2. **Green for 0-1 occupied** - Should stay green even with 1 person
3. **All other tables disabled** - Tables 2-4 (Floor 1) and all Floor 2 tables show grey

## 📞 Need More Help?

Check Serial Monitor output and compare with expected outputs above. The debug messages will tell you exactly where the issue is:
- No `[FSR]` messages → Sensor not reading
- No `[API]` messages → Dashboard not requesting data
- No WiFi IP → Connection problem
- FSR value not changing → Hardware issue

---

**Last Updated:** Oct 28, 2025
