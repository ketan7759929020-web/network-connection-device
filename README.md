# Task 03: Network-Connected Device

## Overview
This project connects an ESP32 microcontroller to a Wi-Fi network and periodically sends JSON telemetry data over HTTP without blocking the main loop (`millis()` timing).

## How It Works
- **Connection & Reconnect:** Checks `WiFi.status()` and reconnects cleanly if the connection drops.
- **Periodic Network Reporting:** Sends device status and simulated sensor data every 5 seconds using `HTTPClient`.
- **Non-Blocking Timing:** Uses `millis()` instead of long blocking loops so the device stays maintainable and responsive.
