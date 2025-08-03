# Student Verification Assistant (SVA) Terminal - Arduino Code

## Project Overview

The Student Verification Assistant (SVA) Terminal is an embedded system designed to automate student verification and attendance logging using biometric data (face and fingerprint recognition). This Arduino-based terminal integrates with a web-based management dashboard (developed separately) via Wi-Fi to manage student records, courses, and attendance logs.

## Features

- **Biometric Verification:** Supports both face recognition (simulated, requires external processing) and fingerprint scanning for student identification.
- **Interactive UI:** Features a 2.8" TFT Touchscreen for intuitive user interaction, displaying various screens for different stages of the verification process.
- **Wi-Fi Connectivity:** Utilizes an ESP8266 or ESP32 module to connect to a Wi-Fi network and communicate with a remote Flask/Firebase backend API.
- **Attendance Logging:** Automatically logs student attendance to the backend after successful verification.
- **Modular Design:** Code is structured into logical functions for UI drawing, sensor interaction, and API communication.

## Hardware Requirements

To build the SVA Terminal, you will need the following hardware components:

1.  **Arduino Mega 2560:** The main microcontroller board.
2.  **OV7670 Camera Module:** For capturing student faces (requires external processing for actual face recognition).
3.  **2.8" TFT Touchscreen (ILI9341 controller with XPT2046 touch controller):** For displaying the user interface and receiving touch input.
4.  **R307 Fingerprint Module:** For fingerprint enrollment and verification.
5.  **ESP8266 (e.g., NodeMCU ESP-12E) or ESP32 (e.g., ESP32-WROOM-32):** For Wi-Fi connectivity.
6.  **Logic Level Shifter (e.g., Bi-directional 4-channel level shifter):** **Crucial** for safely interfacing the 5V Arduino Mega with the 3.3V ESP module, especially on the TX line from Arduino to ESP RX.
7.  **Jumper Wires:** For making connections.
8.  **Breadboard (optional):** For easier prototyping.
9.  **5V Power Supply:** For the Arduino Mega and potentially external power for the ESP module if needed.

## Software Requirements

- **Arduino IDE:** Download and install the latest version from [arduino.cc](https://www.arduino.cc/en/software).
- **Arduino Libraries:** Install the following libraries via the Arduino IDE's Library Manager (`Sketch > Include Library > Manage Libraries...`):
    -   `Adafruit GFX Library`
    -   `Adafruit ILI9341 Library`
    -   `Adafruit TouchScreen Library`
    -   `Adafruit Fingerprint Sensor Library`
    -   `ArduinoJson` (version 6 or later is recommended)

## Wiring Diagram (Conceptual)

**Important:** Always refer to specific pinouts and wiring diagrams for your exact modules. The following is a conceptual guide.

### Arduino Mega to 2.8" TFT Touchscreen (ILI9341 + XPT2046)

| TFT Pin | Arduino Mega Pin | Notes |
| :------ | :--------------- | :---- |
| VCC     | 5V               |       |
| GND     | GND              |       |
| CS      | Digital 10       | TFT_CS |
| DC      | Digital 9        | TFT_DC |
| RST     | Digital 8        | TFT_RST (or -1 for Arduino RESET) |
| MOSI    | Digital 51       | Hardware SPI |
| MISO    | Digital 50       | Hardware SPI |
| SCK     | Digital 52       | Hardware SPI |
| T_CLK   | Digital 8        | Touchscreen Clock (XP) |
| T_CS    | Digital 9        | Touchscreen Chip Select (YM) |
| T_DIN   | Analog A2        | Touchscreen Data In (XM) |
| T_DO    | Analog A3        | Touchscreen Data Out (YP) |

### Arduino Mega to R307 Fingerprint Module

| R307 Pin | Arduino Mega Pin | Notes |
| :------- | :--------------- | :---- |
| VCC      | 5V               |       |
| GND      | GND              |       |
| TX       | Digital 10       | Connect to Arduino RX (SoftwareSerial) |
| RX       | Digital 11       | Connect to Arduino TX (SoftwareSerial) |

### Arduino Mega to ESP8266/ESP32 (using Logic Level Shifter)

| ESP Pin | Logic Level Shifter (LV) | Logic Level Shifter (HV) | Arduino Mega Pin | Notes |
| :------ | :----------------------- | :----------------------- | :--------------- | :---- |
| VCC/3V3 | 3.3V                     | 5V                       | 3.3V (or external 3.3V supply) | ESP is 3.3V device |
| GND     | GND                      | GND                      | GND              |       |
| TX      | LV_TX                    | HV_TX                    | RX1 (Pin 19)     | Hardware Serial1 RX |
| RX      | LV_RX                    | HV_RX                    | TX1 (Pin 18)     | Hardware Serial1 TX (via shifter) |

## Installation and Setup

1.  **Download the Code:**
    Download the `sva_terminal_main.ino` file from this repository.

2.  **Open in Arduino IDE:**
    Open the `sva_terminal_main.ino` file in your Arduino IDE.

3.  **Install Libraries:**
    Ensure all required libraries (listed in Software Requirements) are installed via the Arduino IDE's Library Manager.

4.  **Configure `sva_terminal_main.ino`:**
    *   **TFT & Touchscreen Calibration:** Run the `TouchScreen_Calibr_native` example sketch (from `Adafruit TouchScreen` library) to get your specific `TS_MINX`, `TS_MINY`, `TS_MAXX`, `TS_MAXY` values. **Update these values** in `sva_terminal_main.ino`.
    *   **Backend URL:** Replace `const String BACKEND_BASE_URL = "http://localhost:5000/api";` with the actual base URL of your deployed Flask backend (e.g., `https://your-render-app.onrender.com/api`).
    *   **Wi-Fi Credentials:** Replace `const String WIFI_SSID = "YOUR_SSID";` and `const String WIFI_PASSWORD = "YOUR_PASSWORD";` with your actual Wi-Fi network name and password.

5.  **Upload to Arduino Mega:**
    *   Connect your Arduino Mega to your computer via USB.
    *   In Arduino IDE, go to `Tools > Board` and select `Arduino Mega or Mega 2560`.
    *   Go to `Tools > Port` and select the correct serial port.
    *   Click the `Upload` button.

## Usage

Once the code is uploaded and the hardware is connected:

1.  **Power On:** The SVA Terminal will power on and attempt to connect to the configured Wi-Fi network.
2.  **Idle Screen:** After successful Wi-Fi connection, the `Idle/Welcome Screen` will be displayed.
3.  **Start Verification:** Touch the "Start Verification" button on the screen.
4.  **Face Scanning:** The screen will transition to `Scanning Face...`. (In a real scenario, the camera would capture an image and send it for processing. For this project, it's simulated to proceed to the next step after a delay).
5.  **Student Information:** If face verification is successful (simulated or actual), the `Student Information Screen` will display the student's details.
6.  **Fingerprint Scanning:** The screen will then prompt for fingerprint scanning. Place the student's finger on the R307 Fingerprint Module.
7.  **Verification Result:**
    *   If both face (simulated) and fingerprint verification are successful, the `VERIFIED` screen will appear, and attendance will be logged to the backend.
    *   If any step fails, an `ERROR` screen with a specific message will be displayed.
8.  **Return to Idle:** After a few seconds on the `VERIFIED` or `ERROR` screen, the terminal will automatically return to the `Idle/Welcome Screen`, ready for the next student.

## Troubleshooting

-   **"No JSON response received or failed to extract." / Network Errors:**
    -   Verify your `BACKEND_BASE_URL` is correct and accessible from your network.
    -   Ensure your Flask backend is running and reachable.
    -   Check Wi-Fi credentials (`WIFI_SSID`, `WIFI_PASSWORD`).
    -   Confirm ESP module is properly powered and connected.
    -   Check logic level shifter connections.
-   **TFT Display Issues:**
    -   Verify TFT wiring (SPI pins, CS, DC, RST).
    -   Ensure `Adafruit GFX` and `Adafruit ILI9341` libraries are installed.
    -   Check `tft.setRotation()` value.
-   **Touchscreen Not Responding / Incorrect Coordinates:**
    -   Verify Touchscreen wiring (YP, XM, YM, XP).
    -   Ensure `Adafruit TouchScreen` library is installed.
    -   **Recalibrate your touchscreen** and update `TS_MINX`, `TS_MINY`, `TS_MAXX`, `TS_MAXY` values in the code.
-   **Fingerprint Module Issues:**
    -   Verify R307 wiring (TX/RX, VCC/GND).
    -   Ensure `Adafruit Fingerprint Sensor Library` is installed.
    -   Test with the `enroll` and `fingerprint` example sketches first.
-   **`deserializeJson() failed` / JSON Parsing Errors:**
    -   Ensure `ArduinoJson` library is installed.
    -   Check the size of `DynamicJsonDocument` (e.g., `DynamicJsonDocument doc(512);`). You might need to increase it if your JSON responses are larger.
    -   Verify the JSON response format from your backend matches what the Arduino expects.
-   **Arduino Mega Not Uploading:**
    -   Select the correct board (`Arduino Mega or Mega 2560`) and port in the Arduino IDE.
    -   Ensure USB cable is properly connected.

## Future Enhancements

-   **Actual Face Recognition:** Integrate with a more powerful external system (e.g., Raspberry Pi with OpenCV, or a cloud AI service) for real-time face recognition using the OV7670 camera.
-   **Exam-Specific Verification:** Implement logic to fetch the current exam from the backend and verify students against enrolled courses for that specific exam.
-   **User Management on Terminal:** Allow administrators to enroll new fingerprints directly from the terminal UI.
-   **Offline Mode:** Implement local caching of student data for limited offline operation.
-   **Power Management:** Optimize power consumption for battery-powered deployments.
-   **Robust Error Handling:** More detailed error messages and recovery mechanisms.

---

**Developed by Manus AI for the Student Verification Assistant Project.**

