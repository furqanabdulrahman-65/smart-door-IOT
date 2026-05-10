# IoT Advanced Smart Door Project

This is a complete implementation for a Smart Door system, including ESP32 hardware code, a Python backend API, and a beautiful web interface.

## 1. Hardware (ESP32)
Navigate to `hardware/src/main.cpp`.
Flash this to an ESP32 using Arduino IDE or PlatformIO.
Dependencies required in Arduino IDE: 
- `WiFi`
- `PubSubClient` (by Nick O'Leary)
- `ESP32Servo`

Make sure to change `YOUR_WIFI_SSID` and `YOUR_WIFI_PASSWORD` to your actual Wi-Fi credentials before flashing.

## 2. Backend (Python FastAPI)
Navigate to the `backend/` directory.

1. Install the required Python packages:
   ```bash
   pip install -r requirements.txt
   ```
2. Run the server:
   ```bash
   python -m uvicorn app.main:app --reload
   ```

The backend connects to a public MQTT broker (`broker.hivemq.com`) for communication with the hardware and serves the API for the frontend at `http://localhost:8000`.

## 3. Frontend (Web UI)
Navigate to `frontend/public/` and double click `index.html` to open it in your web browser.

It will automatically connect to the backend running on `localhost:8000` to display the door's sensor status and allow you to send Lock/Unlock commands to the ESP32.
