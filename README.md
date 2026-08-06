# ESP32 Wi-Fi LED Control

A simple web-based LED controller built on the ESP32. The board hosts its own web server and serves a control page that lets you start/stop a blinking LED remotely — over your local Wi-Fi network, no app required.

## Overview

The ESP32 connects to a Wi-Fi network and starts an HTTP server on port 80. Visiting the board's IP address from any browser (phone, laptop, etc.) shows a simple control page with two buttons: **START BLINK** and **STOP BLINK**. The LED blinking itself is handled in a non-blocking way using `millis()`, so the server stays responsive at all times instead of freezing during `delay()` calls.

## Features

- Wi-Fi connectivity with automatic connection on boot
- Built-in HTTP server (no external libraries beyond `WiFi.h`)
- Simple, mobile-friendly control web page (inline HTML/CSS, no external assets)
- Non-blocking LED blink logic — server keeps handling requests while the LED blinks
- Live status display (BLINKING / OFF) on the web page

## Tech Stack

- **Hardware:** ESP32
- **Framework:** Arduino (via PlatformIO)
- **Language:** C++

## Project Structure

```
Esp2/
├── src/
│   └── main.cpp          # Main application logic
├── include/
│   └── secrets.h.example # Template for Wi-Fi credentials
├── platformio.ini        # PlatformIO project configuration
└── .gitignore
```

## How to Run

1. Clone this repository
2. Open the project in [PlatformIO](https://platformio.org/) (VS Code extension or CLI)
3. Copy `include/secrets.h.example` to `include/secrets.h` and fill in your own Wi-Fi credentials:
   ```cpp
   const char *ssid = "YOUR_WIFI_SSID";
   const char *password = "YOUR_WIFI_PASSWORD";
   ```
   > `secrets.h` is gitignored so your credentials are never committed.
4. Connect your ESP32 board via USB
5. Build and upload:
   ```
   pio run --target upload
   ```
6. Open the Serial Monitor (115200 baud) to see the assigned IP address once connected
7. Visit that IP address in a browser to control the LED

## Known Limitations

- Wi-Fi credentials are compiled into the firmware (no runtime configuration portal)
- Single-client web server — not designed for multiple simultaneous connections
- No HTTPS/authentication — intended for local network use only

## What We Learned

Working on this project helped us understand non-blocking timing patterns on embedded systems (millis() vs delay()), and how to implement a minimal HTTP server directly on a microcontroller without relying on external web frameworks.

## Contributors

- [Mohammadreza Osuli](https://github.com/MoRe-O)
- [Hossein Sabzforoush](https://github.com/HosseinSabzforoush)
