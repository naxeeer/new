# SVA Terminal - Backend Integration Guide

## 1. Overview of Integration Architecture

The Student Verification Assistant (SVA) system employs a client-server architecture to facilitate seamless communication between the Arduino-based terminal and the web-based management dashboard. The Arduino Mega serves as the primary microcontroller for interacting with biometric sensors (OV7670 camera for face, R307 for fingerprint) and the TFT touchscreen for user interface. An ESP8266 or ESP32 Wi-Fi module acts as a crucial bridge, providing internet connectivity to the Arduino, enabling it to communicate with the remote backend API.

### Architectural Components:

1.  **Arduino Mega 2560 (Client):**
    *   **Role:** Controls hardware components (TFT, Fingerprint, Camera), manages the user interface, and initiates communication with the backend.
    *   **Communication:** Sends HTTP requests (GET/POST) to the Flask backend via the ESP Wi-Fi module.
    *   **Data Handling:** Constructs JSON payloads for requests and parses JSON responses from the backend.

2.  **ESP8266/ESP32 Wi-Fi Module (Communication Bridge):**
    *   **Role:** Provides Wi-Fi connectivity to the Arduino Mega, acting as a serial-to-Wi-Fi gateway.
    *   **Communication:** Receives AT commands from the Arduino Mega over a serial (UART) connection, translates them into Wi-Fi operations (connecting to network, making HTTP requests), and sends responses back to the Arduino.

3.  **Flask Backend (Server):**
    *   **Role:** Serves as the central API for the SVA system, handling business logic, data storage, and authentication.
    *   **Technology:** Built with Python Flask, integrated with Firebase Firestore for database operations.
    *   **API Endpoints:** Exposes RESTful API endpoints for student management, course management, attendance logging, and specific Arduino integration tasks (e.g., `/verify-face`, `/verify-fingerprint`, `/log-attendance`).
    *   **Data Storage:** Persists all student, course, and attendance data in Firebase Firestore.

4.  **Firebase Firestore (Database):**
    *   **Role:** A NoSQL cloud database used by the Flask backend to store and retrieve all SVA system data.
    *   **Features:** Provides real-time data synchronization, scalability, and robust data management.

5.  **Web Dashboard (Client):**
    *   **Role:** A React-based web application providing a user-friendly interface for administrators to manage students, courses, and view attendance records.
    *   **Communication:** Interacts with the same Flask backend API as the Arduino terminal.

### Data Flow Summary:

-   The Arduino Mega, based on user interaction or sensor input, constructs an HTTP request (e.g., a POST request with a JSON payload for student verification).
-   This request is sent as AT commands over serial to the ESP Wi-Fi module.
-   The ESP module connects to the internet, executes the HTTP request to the Flask backend, and receives the response.
-   The ESP module then sends the HTTP response (including status codes and JSON body) back to the Arduino Mega over serial.
-   The Arduino Mega parses the JSON response, updates its UI, and performs subsequent actions (e.g., prompts for fingerprint, logs attendance).
-   The Flask backend processes the request, interacts with Firebase Firestore, and sends back appropriate JSON responses.

This architecture ensures a clear separation of concerns, allowing the Arduino to focus on hardware control and UI, while the Flask backend handles complex data management and business logic, leveraging Firebase for scalable and reliable data storage.



## 2. Communication Flow Details

This section details the step-by-step communication flow between the Arduino Terminal and the Flask Backend for key operations: Student Verification and Attendance Logging.

### 2.1. Student Verification Flow

Student verification involves two primary steps: face recognition (simulated on Arduino) and fingerprint matching. The Arduino orchestrates these steps by communicating with the backend.

#### Step-by-Step Process:

1.  **User Initiates Verification (Arduino UI):**
    *   The student interacts with the SVA Terminal, typically by touching a "Start Verification" button on the TFT screen.
    *   **Arduino Action:** The Arduino transitions to a `STATE_FACE_SCANNING` screen.

2.  **Face Scan (Simulated on Arduino):**
    *   The OV7670 camera would theoretically capture the student's face. For this project, the face recognition is simulated due to Arduino's limitations.
    *   **Arduino Action:** After a short delay (simulating scan time), the Arduino prepares a JSON payload containing the `student_id` (e.g., `"STU001"`) to send to the backend.

3.  **Arduino Sends Face Verification Request:**
    *   **Arduino Action:** The Arduino constructs an HTTP POST request to the `/api/verify-face` endpoint of the Flask backend.
    *   **JSON Payload Example:**
        ```json
        {
          "student_id": "STU001"
        }
        ```
    *   **Communication:** This request is sent via AT commands to the ESP Wi-Fi module (`AT+HTTPURL`, `AT+HTTPHEADER`, `AT+HTTPCPOST`).

4.  **Backend Processes Face Verification:**
    *   **Flask Backend Action:** The `/api/verify-face` endpoint receives the `student_id`.
    *   **Firebase Interaction:** The backend queries Firebase Firestore to retrieve the student's record based on the provided `student_id`.
    *   **Logic:** It checks if the student exists and if their record is valid. (In a real system, it would compare the captured face data against stored biometric templates).
    *   **Response:** The backend constructs a JSON response indicating whether the student was `verified` and includes the student's details if found.

5.  **Backend Sends Face Verification Response:**
    *   **Flask Backend Action:** Sends an HTTP response (e.g., 200 OK) with the JSON payload back to the ESP module.
    *   **JSON Response Example (Success):**
        ```json
        {
          "student": {
            "student_id": "STU001",
            "name": "John Doe",
            "department": "Computer Science",
            "fingerprint_template_id": 1234
          },
          "verified": true
        }
        ```
    *   **JSON Response Example (Failure):**
        ```json
        {
          "error": "Student not found",
          "verified": false
        }
        ```

6.  **Arduino Receives and Parses Face Verification Response:**
    *   **Arduino Action:** The ESP module relays the HTTP response back to the Arduino Mega over serial. The Arduino extracts and parses the JSON body using `ArduinoJson`.
    *   **UI Update:**
        *   If `verified` is `true`, the Arduino updates `currentStudentId`, `currentStudentName`, etc., and transitions to `STATE_STUDENT_INFO`, displaying the student's details on the TFT screen.
        *   If `verified` is `false`, the Arduino transitions to `STATE_ERROR` and displays "Face Not Recognized."

### 2.2. Fingerprint Verification Flow

This step follows a successful (simulated) face verification, prompting the student for fingerprint input.

#### Step-by-Step Process:

1.  **User Initiates Fingerprint Scan (Arduino UI/Sensor):**
    *   The student is prompted on the TFT screen to place their finger on the R307 Fingerprint Module.
    *   **Arduino Action:** The Arduino transitions to `STATE_FINGERPRINT_SCANNING`.

2.  **Fingerprint Scan (R307 Module):**
    *   The R307 module captures the fingerprint image and processes it to generate a template.
    *   **Arduino Action:** The Arduino reads the fingerprint template ID from the R307 module.

3.  **Arduino Sends Fingerprint Verification Request:**
    *   **Arduino Action:** The Arduino constructs an HTTP POST request to the `/api/verify-fingerprint` endpoint of the Flask backend.
    *   **JSON Payload Example:**
        ```json
        {
          "student_id": "STU001",
          "fingerprint_template_id": 1234
        }
        ```
    *   **Communication:** This request is sent via AT commands to the ESP Wi-Fi module.

4.  **Backend Processes Fingerprint Verification:**
    *   **Flask Backend Action:** The `/api/verify-fingerprint` endpoint receives the `student_id` and `fingerprint_template_id`.
    *   **Firebase Interaction:** The backend queries Firebase to retrieve the student's record and compares the provided `fingerprint_template_id` with the one stored in the student's profile.
    *   **Response:** The backend constructs a JSON response indicating whether the fingerprint was `verified`.

5.  **Backend Sends Fingerprint Verification Response:**
    *   **Flask Backend Action:** Sends an HTTP response (e.g., 200 OK) with the JSON payload back to the ESP module.
    *   **JSON Response Example (Success):**
        ```json
        {
          "verified": true
        }
        ```
    *   **JSON Response Example (Failure):**
        ```json
        {
          "error": "Fingerprint mismatch",
          "verified": false
        }
        ```

6.  **Arduino Receives and Parses Fingerprint Verification Response:**
    *   **Arduino Action:** The ESP module relays the HTTP response back to the Arduino. The Arduino extracts and parses the JSON body.
    *   **Logic:** If `verified` is `true`, the Arduino proceeds to log attendance. If `verified` is `false`, it transitions to `STATE_ERROR` and displays "Fingerprint Mismatch."

### 2.3. Attendance Logging Flow

This step occurs automatically after successful face and fingerprint verification.

#### Step-by-Step Process:

1.  **Arduino Prepares Attendance Log:**
    *   **Arduino Action:** After successful biometric verification, the Arduino gathers necessary information: `student_id`, `course_id` (e.g., from a pre-fetched exam schedule or a default), `verification_method` (e.g., "face_and_fingerprint"), `status` (e.g., "present"), and any `notes`.

2.  **Arduino Sends Attendance Log Request:**
    *   **Arduino Action:** The Arduino constructs an HTTP POST request to the `/api/log-attendance` endpoint of the Flask backend.
    *   **JSON Payload Example:**
        ```json
        {
          "student_id": "STU001",
          "course_id": "COURSE001",
          "verification_method": "face_and_fingerprint",
          "status": "present",
          "notes": "Verified successfully at terminal"
        }
        ```
    *   **Communication:** This request is sent via AT commands to the ESP Wi-Fi module.

3.  **Backend Processes Attendance Log:**
    *   **Flask Backend Action:** The `/api/log-attendance` endpoint receives the attendance data.
    *   **Firebase Interaction:** The backend creates a new document in the `attendance_logs` collection in Firebase Firestore.
    *   **Response:** The backend constructs a JSON response indicating the success or failure of the logging operation.

4.  **Backend Sends Attendance Log Response:**
    *   **Flask Backend Action:** Sends an HTTP response (e.g., 201 Created or 200 OK) with the JSON payload back to the ESP module.
    *   **JSON Response Example (Success):**
        ```json
        {
          "success": true,
          "message": "Attendance logged successfully"
        }
        ```

5.  **Arduino Receives Attendance Log Response:**
    *   **Arduino Action:** The ESP module relays the HTTP response back to the Arduino. The Arduino extracts and parses the JSON body.
    *   **UI Update:** The Arduino transitions to `STATE_VERIFIED` and displays a success message (e.g., "VERIFIED"). If logging fails, it might display a more specific error related to attendance logging, though typically the verification step is the primary gate.

This detailed flow ensures that every interaction between the Arduino terminal and the backend is clearly defined and handled, leading to a robust and reliable SVA system.



## 3. API Endpoint Usage

The Arduino Terminal interacts with specific API endpoints exposed by the Flask backend. This section summarizes the purpose and expected usage of each relevant endpoint from the Arduino's perspective.

### 3.1. `/api/verify-face` (POST)

*   **Purpose:** To verify a student's identity based on simulated face recognition.
*   **Arduino Usage:** Sent after the initial "Start Verification" touch on the Idle screen. The Arduino sends a `student_id` to the backend.
*   **Request Body (JSON):**
    ```json
    {
      "student_id": "<student_id_string>"
    }
    ```
*   **Expected Response (JSON):**
    *   **Success (HTTP 200 OK):**
        ```json
        {
          "student": {
            "student_id": "<student_id_string>",
            "name": "<student_name_string>",
            "department": "<department_string>",
            "fingerprint_template_id": <integer_id>
          },
          "verified": true
        }
        ```
    *   **Failure (HTTP 404 Not Found or 400 Bad Request):**
        ```json
        {
          "error": "<error_message_string>",
          "verified": false
        }
        ```
*   **Arduino Action on Response:** If `verified` is `true`, the Arduino updates its internal state with student details and proceeds to the fingerprint scanning stage. If `verified` is `false`, it displays an error message.

### 3.2. `/api/verify-fingerprint` (POST)

*   **Purpose:** To verify a student's identity based on fingerprint matching.
*   **Arduino Usage:** Sent after a successful face verification and when the R307 fingerprint module provides a template ID. The Arduino sends the `student_id` (obtained from face verification) and the `fingerprint_template_id`.
*   **Request Body (JSON):**
    ```json
    {
      "student_id": "<student_id_string>",
      "fingerprint_template_id": <integer_id>
    }
    ```
*   **Expected Response (JSON):**
    *   **Success (HTTP 200 OK):**
        ```json
        {
          "verified": true
        }
        ```
    *   **Failure (HTTP 404 Not Found or 400 Bad Request):**
        ```json
        {
          "error": "<error_message_string>",
          "verified": false
        }
        ```
*   **Arduino Action on Response:** If `verified` is `true`, the Arduino proceeds to log attendance. If `verified` is `false`, it displays an error message.

### 3.3. `/api/log-attendance` (POST)

*   **Purpose:** To record a student's attendance after successful biometric verification.
*   **Arduino Usage:** Sent automatically after both face and fingerprint verification steps are successful. The Arduino sends comprehensive attendance details.
*   **Request Body (JSON):**
    ```json
    {
      "student_id": "<student_id_string>",
      "course_id": "<course_id_string>",
      "verification_method": "<method_string>", // e.g., "face_and_fingerprint"
      "status": "<status_string>",             // e.g., "present"
      "notes": "<notes_string>"                // Optional
    }
    ```
*   **Expected Response (JSON):**
    *   **Success (HTTP 201 Created or 200 OK):**
        ```json
        {
          "success": true,
          "message": "<success_message_string>"
        }
        ```
    *   **Failure (HTTP 400 Bad Request or 500 Internal Server Error):**
        ```json
        {
          "error": "<error_message_string>"
        }
        ```
*   **Arduino Action on Response:** The Arduino processes the response to confirm successful logging. It then transitions to a success screen or handles any logging errors (though typically verification errors are handled earlier).

### 3.4. `/api/exam-today` (GET)

*   **Purpose:** To retrieve information about the current day's scheduled exams. This endpoint is crucial for the Arduino to know which courses are active for attendance logging.
*   **Arduino Usage:** Can be called at startup or periodically to fetch the current exam schedule. The Arduino would then use the `course_id` from this response when logging attendance.
*   **Request Parameters:** None.
*   **Expected Response (JSON):**
    *   **Success (HTTP 200 OK):**
        ```json
        [
          {
            "course_id": "<course_id_string>",
            "name": "<course_name_string>",
            "department": "<department_string>",
            "exam_time": "<HH:MM_string>",
            "venue": "<venue_string>"
          }
          // ... potentially more courses if multiple exams today
        ]
        ```
    *   **No Exams (HTTP 200 OK with empty array):**
        ```json
        []
        ```
*   **Arduino Action on Response:** The Arduino would parse this response to determine the active `course_id` for attendance logging. If multiple exams are scheduled, it might need additional logic to select the relevant one (e.g., based on current time or student's enrollment).



## 4. Error Handling and Recovery Strategies

Robust error handling is paramount for a reliable system like the SVA Terminal. This section outlines how errors are managed at different layers of the integration, from the Arduino to the backend, and strategies for recovery.

### 4.1. Arduino Terminal Error Handling

Errors on the Arduino side can stem from hardware malfunctions, communication issues with the ESP module, network problems, or unexpected responses from the backend.

#### Error Detection:

-   **Hardware Errors:** Detected through sensor libraries (e.g., fingerprint module not responding, TFT not initializing).
-   **Serial Communication Errors:** Monitored by checking `ESP_SERIAL.available()` and analyzing the raw responses from the ESP module.
-   **Network Errors:** Identified when `sendATCommand` or `sendJsonPostRequest` functions time out, or when the ESP module returns error codes (e.g., `+HTTPCGET:0,-1` for connection failure).
-   **HTTP Status Codes:** The `extractJsonBody` function (and implicitly the `sendJsonPostRequest` function) should analyze the HTTP status code returned by the ESP module (e.g., `200 OK`, `404 Not Found`, `500 Internal Server Error`).
-   **JSON Parsing Errors:** `ArduinoJson` provides `DeserializationError` to detect malformed or unexpected JSON responses from the backend.

#### Recovery Strategies:

-   **UI Feedback:** Immediate visual feedback on the TFT screen is crucial. `drawErrorScreen()` is used to display clear, concise error messages (e.g., "Network Error", "Face Not Recognized", "Fingerprint Mismatch", "Data Error").
-   **Retry Mechanisms:** For transient network issues, a simple retry mechanism (e.g., attempting Wi-Fi connection multiple times, retrying HTTP requests) can be implemented. However, excessive retries can lead to system freezes.
-   **Return to Idle State:** After displaying an error, the system automatically returns to the `STATE_IDLE` after a short delay. This allows the student to re-attempt the verification process.
-   **Serial Debugging:** Extensive use of `Serial.println()` statements helps in diagnosing issues by providing detailed logs to the Arduino Serial Monitor.
-   **Hardware Reset:** In severe cases, a physical or programmatic reset of the ESP module or the entire Arduino can be a last resort to clear persistent errors.

### 4.2. Flask Backend Error Handling

The Flask backend is responsible for handling API requests, interacting with Firebase, and responding to the Arduino terminal and web dashboard. Errors here can include invalid requests, database issues, or internal server problems.

#### Error Detection:

-   **Input Validation:** Flask uses request parsing (e.g., `request.json`) to validate incoming JSON payloads. Missing or malformed fields result in `400 Bad Request` responses.
-   **Firebase Errors:** Exceptions are caught during Firebase Firestore operations (e.g., document not found, permission denied, network issues with Firebase).
-   **Internal Server Errors:** Unexpected errors or unhandled exceptions result in `500 Internal Server Error`.

#### Recovery Strategies:

-   **Standard HTTP Status Codes:** The backend returns appropriate HTTP status codes (e.g., 200 OK, 201 Created, 400 Bad Request, 404 Not Found, 500 Internal Server Error) to inform the client (Arduino or web dashboard) about the outcome of the request.
-   **Consistent Error Responses:** All error responses follow a consistent JSON format: `{"error": "Error message description"}`. This allows the Arduino to parse and display meaningful error messages.
-   **Logging:** The Flask application should implement robust logging (e.g., using Python's `logging` module) to record errors, warnings, and informational messages. These logs are crucial for debugging and monitoring the backend.
-   **Firebase Security Rules:** Proper Firebase security rules prevent unauthorized access and data corruption, acting as a first line of defense against certain types of errors.
-   **Database Transactionality:** For critical operations (e.g., logging attendance), using Firebase transactions can ensure atomicity and prevent data inconsistencies.

### 4.3. Integration-Level Best Practices for Robustness

-   **Timeouts:** Implement reasonable timeouts for all network operations on the Arduino side to prevent the system from hanging indefinitely if the backend is unresponsive.
-   **Idempotency:** Design API endpoints to be idempotent where possible, meaning that making the same request multiple times has the same effect as making it once. This helps in handling retries without unintended side effects.
-   **Connection Management:** On the Arduino, ensure that the ESP module maintains a stable Wi-Fi connection. Periodically checking the connection status and re-connecting if necessary can improve reliability.
-   **Graceful Degradation:** Consider how the system behaves if a component fails. For example, if the fingerprint sensor fails, can the system still proceed with face-only verification (if that's an acceptable fallback)?
-   **Monitoring:** For a deployed system, set up monitoring for both the Arduino (e.g., via Serial output to a logging system) and the Flask backend (e.g., cloud logging, uptime monitoring) to proactively identify and address issues.
-   **Version Control:** Use version control (Git) for both Arduino and backend codebases to track changes, facilitate collaboration, and enable rollbacks to stable versions.

By implementing these error handling and recovery strategies, the SVA Terminal and its backend integration become more resilient, providing a better user experience and easier maintenance.



## 5. Best Practices for Integration

Achieving a robust, scalable, and maintainable integration between the Arduino Terminal and the Flask/Firebase backend requires adherence to certain best practices. This section outlines key recommendations for developing and maintaining the SVA system.

### 5.1. Code Structure and Modularity

-   **Arduino Code:**
    -   **Modular Functions:** Break down complex tasks (e.g., UI drawing, sensor reading, API calls) into small, reusable functions. This improves readability, testability, and maintainability.
    -   **State Machine:** Utilize a state machine approach (as implemented in `sva_terminal_main.ino`) to manage the UI flow and application logic. This makes transitions between different screens and operational modes clear and predictable.
    -   **Configuration in One Place:** Centralize configurable parameters (Wi-Fi credentials, backend URL, TFT/Touchscreen calibration) at the top of the main sketch or in a separate header file. This simplifies updates and deployment.
    -   **Minimize String Usage:** While `String` objects are convenient, they can lead to memory fragmentation on microcontrollers like the Arduino Mega. Use `char` arrays where possible for fixed-size strings, especially for frequently used or large data.
    -   **Efficient JSON Handling:** Use the `ArduinoJson` library judiciously. Pre-allocate `DynamicJsonDocument` with an appropriate size to avoid runtime memory issues. Calculate the required size using the [ArduinoJson Assistant](https://arduinojson.org/v6/assistant/).

-   **Flask Backend Code:**
    -   **Blueprints:** Organize API endpoints into Flask Blueprints (e.g., `student_routes`, `course_routes`, `attendance_routes`). This keeps the codebase modular and scalable.
    -   **Service Layer:** Separate business logic from API routing. Create a service layer (e.g., `services/firebase_service.py`) to encapsulate interactions with Firebase. This makes the code cleaner and easier to test.
    -   **Configuration Management:** Use environment variables or a dedicated configuration file (e.g., `config.py`) for sensitive information (Firebase credentials) and application settings. Avoid hardcoding.
    -   **Input Validation:** Implement robust input validation for all incoming API requests to ensure data integrity and prevent security vulnerabilities.
    -   **Error Handling:** Implement centralized error handling in Flask to catch exceptions and return consistent, informative error responses.

### 5.2. Communication and Data Exchange

-   **Standard Protocols:** Stick to standard protocols like HTTP/HTTPS and JSON for communication between the Arduino (via ESP) and the backend. This ensures interoperability and leverages existing libraries.
-   **Minimal Data Transfer:** Only send and receive necessary data. Avoid sending large, unnecessary payloads to minimize network traffic and processing overhead on the Arduino.
-   **Asynchronous Operations (where applicable):** While direct asynchronous HTTP requests are challenging on Arduino with AT commands, structure your code to avoid blocking operations. For example, check for ESP responses periodically rather than waiting indefinitely.
-   **Secure Communication (for Production):**
    -   **HTTPS:** For production deployments, ensure your Flask backend is served over HTTPS. This encrypts data in transit, protecting sensitive student information.
    -   **API Keys/Authentication:** Implement API keys or token-based authentication for Arduino-backend communication to prevent unauthorized access to your API endpoints. Firebase Authentication can be extended for this purpose.

### 5.3. Testing and Debugging

-   **Unit Testing:** Write unit tests for individual functions and modules on both the Arduino (using a testing framework if available, or manual testing) and Flask sides. This helps catch bugs early.
-   **Integration Testing:** Thoroughly test the end-to-end workflow, as we did in Phase 2. This ensures that all components work together as expected.
-   **Serial Debugging:** Leverage the Arduino Serial Monitor extensively for debugging. Print variable values, function entry/exit points, and API responses to trace the execution flow.
-   **Backend Logging:** Enable detailed logging in your Flask backend to monitor requests, responses, and errors. This is invaluable for diagnosing issues that occur on the server side.
-   **Postman/Insomnia:** Use API testing tools like Postman or Insomnia to test your Flask backend endpoints independently. This helps verify that the API is functioning correctly before integrating with the Arduino.

### 5.4. Deployment and Maintenance

-   **Version Control:** Use Git for version control for both the Arduino and Flask codebases. This allows for tracking changes, collaborating with others, and easily reverting to previous stable versions.
-   **Deployment Strategy:** Plan your deployment. For Flask, consider platforms like Render, Heroku, or Google Cloud Run. For Firebase, ensure your project is properly set up and secured.
-   **Documentation:** Maintain clear and up-to-date documentation (like this guide, `README.md`, `API_DOCUMENTATION.md`, `HARDWARE_SETUP_GUIDE.md`). Good documentation is critical for future maintenance and onboarding new developers.
-   **Monitoring and Alerts:** Set up monitoring for your deployed backend (e.g., uptime, error rates, response times) and potentially for the Arduino (if it can send telemetry). Configure alerts for critical issues.
-   **Regular Updates:** Keep libraries and dependencies updated on both Arduino and Flask sides to benefit from bug fixes, performance improvements, and security patches.

By following these best practices, you can build a robust, efficient, and maintainable SVA system that effectively integrates your Arduino Terminal with the web dashboard backend.

