# SVA Terminal - Hardware Setup and Wiring Guide

This guide provides detailed instructions for connecting all the hardware components of your Student Verification Assistant (SVA) Terminal. Careful wiring is crucial for the proper functioning of the system.

## 1. Safety First!

- Always disconnect power from your Arduino and other components before making or changing any connections.
- Double-check all connections before applying power.
- Be aware of voltage levels: Arduino Mega operates at 5V, while the ESP modules operate at 3.3V. **A logic level shifter is essential** when connecting the Arduino's 5V TX to the ESP's 3.3V RX to prevent damage to the ESP module.

## 2. Components Overview

Before you begin, ensure you have all the necessary components:

-   **Arduino Mega 2560:** The central microcontroller.
-   **2.8" TFT Touchscreen:** (Typically ILI9341 controller for display, XPT2046 for touch).
-   **OV7670 Camera Module:** For image capture.
-   **R307 Fingerprint Module:** For biometric fingerprint scanning.
-   **ESP8266 (e.g., NodeMCU ESP-12E) or ESP32 (e.g., ESP32-WROOM-32):** For Wi-Fi connectivity.
-   **Bi-directional Logic Level Shifter:** (e.g., 4-channel module).
-   **Jumper Wires:** Male-to-male, male-to-female, female-to-female as needed.
-   **Breadboard:** (Recommended for organizing connections).

## 3. Wiring Instructions

### 3.1. Arduino Mega to 2.8" TFT Touchscreen

Most 2.8" TFT touchscreens use the ILI9341 display controller and XPT2046 touch controller, communicating via SPI. The Arduino Mega has dedicated hardware SPI pins, which are faster and more reliable.

| TFT Pin     | Function         | Arduino Mega Pin | Notes                                       |
| :---------- | :--------------- | :--------------- | :------------------------------------------ |
| **VCC**     | Power            | 5V               | Connect to Arduino's 5V pin.                |
| **GND**     | Ground           | GND              | Connect to Arduino's GND pin.               |
| **CS**      | Chip Select      | Digital 10       | Can be any digital pin, but 10 is common.   |
| **DC**      | Data/Command     | Digital 9        | Can be any digital pin, but 9 is common.    |
| **RST**     | Reset            | Digital 8        | Can be any digital pin, or connect to Arduino RESET and set to -1 in code. |
| **MOSI**    | Master Out Slave In | Digital 51       | Hardware SPI pin on Mega.                   |
| **MISO**    | Master In Slave Out | Digital 50       | Hardware SPI pin on Mega.                   |
| **SCK**     | Serial Clock     | Digital 52       | Hardware SPI pin on Mega.                   |
| **T_CLK**   | Touch Clock      | Digital 8 (XP)   | Used for XPT2046 touch controller.          |
| **T_CS**    | Touch Chip Select | Digital 9 (YM)   | Used for XPT2046 touch controller.          |
| **T_DIN**   | Touch Data In    | Analog A2 (XM)   | Used for XPT2046 touch controller.          |
| **T_DO**    | Touch Data Out   | Analog A3 (YP)   | Used for XPT2046 touch controller.          |

**Important:** Some TFT shields might have fixed pin assignments. Refer to your specific shield's documentation.

### 3.2. Arduino Mega to R307 Fingerprint Module

The R307 module communicates via UART (Serial). We will use `SoftwareSerial` on the Arduino Mega to communicate with it, freeing up the hardware serial port for debugging.

| R307 Pin | Function         | Arduino Mega Pin | Notes                                       |
| :------- | :--------------- | :--------------- | :------------------------------------------ |
| **VCC**  | Power            | 5V               | Connect to Arduino's 5V pin.                |
| **GND**  | Ground           | GND              | Connect to Arduino's GND pin.               |
| **TX**   | Transmit         | Digital 10       | Connects to Arduino's RX (SoftwareSerial).  |
| **RX**   | Receive          | Digital 11       | Connects to Arduino's TX (SoftwareSerial).  |

### 3.3. Arduino Mega to OV7670 Camera Module

Interfacing the OV7670 with Arduino Mega is complex due to its high data rate and the Mega's limited processing power and RAM. This connection is primarily for capturing raw data, which would then be sent to a more powerful system for actual face recognition. For this project, we are simulating the face recognition part.

**Note:** A FIFO buffer (like AL422B) is often used with the OV7670 to buffer image data, making it easier to read with microcontrollers. Without it, direct interfacing can be very challenging.

| OV7670 Pin | Function         | Arduino Mega Pin | Notes                                       |
| :--------- | :--------------- | :--------------- | :------------------------------------------ |
| **VCC**    | Power            | 3.3V             | OV7670 typically operates at 3.3V.          |
| **GND**    | Ground           | GND              |                                             |
| **SDA**    | SCCB Data        | Digital 20 (SDA) | I2C communication for camera configuration. |
| **SCL**    | SCCB Clock       | Digital 21 (SCL) | I2C communication for camera configuration. |
| **VSYNC**  | Vertical Sync    | Digital 2        | External Interrupt pin (INT0) recommended.  |
| **HREF**   | Horizontal Ref   | Digital 3        | External Interrupt pin (INT1) recommended.  |
| **PCLK**   | Pixel Clock      | Digital 4        | Used to read pixel data.                    |
| **D0-D7**  | Data Pins        | Digital 22-29    | Connect to available digital pins.          |
| **XCLK**   | External Clock   | Digital 5        | Generated by Arduino for camera.            |

**Important:** You might need to use a dedicated library and potentially a FIFO buffer for stable operation.

### 3.4. Arduino Mega to ESP8266/ESP32 (via Logic Level Shifter)

This connection enables Wi-Fi communication. The ESP module operates at 3.3V, while the Arduino Mega's TX is 5V. A logic level shifter is **mandatory** for the Arduino TX to ESP RX connection to prevent damage.

| ESP Pin   | Function         | Logic Level Shifter (LV) | Logic Level Shifter (HV) | Arduino Mega Pin | Notes                                       |
| :-------- | :--------------- | :----------------------- | :----------------------- | :--------------- | :------------------------------------------ |
| **VCC/3V3** | Power            | 3.3V                     | 5V                       | 3.3V (or external 3.3V supply) | ESP is 3.3V device. Ensure adequate current. |
| **GND**   | Ground           | GND                      | GND                      | GND              |                                             |
| **TX**    | Transmit (ESP)   | LV_TX                    | HV_TX                    | RX1 (Pin 19)     | Connects to Arduino's Hardware Serial1 RX.  |
| **RX**    | Receive (ESP)    | LV_RX                    | HV_RX                    | TX1 (Pin 18)     | Connects to Arduino's Hardware Serial1 TX. **Requires Level Shifter** |

**Logic Level Shifter Connection:**

-   **HV (High Voltage) side:** Connect to Arduino Mega's 5V and GND.
-   **LV (Low Voltage) side:** Connect to ESP module's 3.3V and GND.
-   Connect Arduino Mega's TX1 (Pin 18) to an HV input on the shifter. Connect the corresponding LV output to ESP's RX.
-   Connect ESP's TX to an LV input on the shifter. Connect the corresponding HV output to Arduino Mega's RX1 (Pin 19).

## 4. Final Checks

-   **Power Supply:** Ensure your Arduino Mega has a stable 5V power supply. If using an external 3.3V supply for the ESP, ensure it's also stable and shares a common ground with the Arduino.
-   **Connections:** Double-check every wire. A single misplaced wire can prevent the entire system from working or even damage components.
-   **Software Configuration:** Remember to update the pin definitions, Wi-Fi credentials, backend URL, and touchscreen calibration values in the `sva_terminal_main.ino` sketch before uploading.

By following these detailed wiring instructions, you should be able to successfully assemble the hardware for your SVA Terminal. If you encounter any issues, refer to the troubleshooting section in the main `README.md` file.

