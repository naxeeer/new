// sva_terminal_main.ino
// Main Arduino Sketch for SVA Terminal

#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <TouchScreen.h>
#include <ArduinoJson.h>

// TFT Pins (Adjust as needed for your setup)
#define TFT_CS   10
#define TFT_DC   9
#define TFT_RST  8  // Or set to -1 and connect to Arduino RESET pin

Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);

// Touchscreen Pins (Adjust as needed for your setup)
#define YP A3  // must be an analog pin, use A3 for 2.8" touch shield
#define XM A2  // must be an analog pin, use A2 for 2.8" touch shield
#define YM 9   // can be a digital pin, use 9 for 2.8" touch shield
#define XP 8   // can be a digital pin, use 8 for 2.8" touch shield

// Calibrated values for the touchscreen. YOU MUST CALIBRATE YOUR SCREEN AND UPDATE THESE VALUES.
// Run the TouchScreen_Calibr_native example to get your own values.
#define TS_MINX 150
#define TS_MINY 120
#define TS_MAXX 920
#define TS_MAXY 940

// For better pressure sensitivity, use a higher resistance value
#define MINPRESSURE 10
#define MAXPRESSURE 1000

TouchScreen ts = TouchScreen(XP, YP, XM, YM, 300);

// ESP Serial Communication
#define ESP_SERIAL Serial1 // Use Serial1 for communication with ESP module

// Backend URL (REPLACE WITH YOUR ACTUAL BACKEND URL)
const String BACKEND_BASE_URL = "http://localhost:5000/api"; 

// Wi-Fi Credentials (REPLACE WITH YOUR ACTUAL WI-FI CREDENTIALS)
const String WIFI_SSID = "YOUR_SSID";
const String WIFI_PASSWORD = "YOUR_PASSWORD";

// UI States
enum UIState {
  STATE_IDLE,
  STATE_FACE_SCANNING,
  STATE_STUDENT_INFO,
  STATE_FINGERPRINT_SCANNING,
  STATE_VERIFIED,
  STATE_ERROR
};

UIState currentUIState = STATE_IDLE;

// Global variables to hold student/course info
String currentStudentId = "";
String currentStudentName = "";
String currentStudentDepartment = "";
String currentStudentCourses = "";
String currentCourseId = "";
String currentCourseName = "";

// Function Prototypes
void drawIdleScreen();
void drawFaceScanningScreen();
void drawStudentInfoScreen(String name, String studentId, String department, String courses);
void drawFingerprintScanningScreen();
void drawSuccessScreen(String message);
void drawErrorScreen(String errorMessage);

String sendATCommand(String command, const int timeout);
String sendJsonPostRequest(String url, String jsonPayload);
String extractJsonBody(String httpResponse);

void connectWifi();
void verifyStudentFace(String studentId);
void verifyStudentFingerprint(String studentId, int fingerprintTemplateId);
void logAttendance(String studentId, String courseId, String verificationMethod, String status, String notes);

void setup() {
  Serial.begin(115200);   // Serial communication with computer (for debugging)
  ESP_SERIAL.begin(115200); // Serial communication with ESP module

  tft.begin();
  tft.setRotation(3); // Adjust as needed for landscape or portrait

  Serial.println("\nSVA Terminal Initializing...");
  
  connectWifi(); // Connect to Wi-Fi at startup
  drawIdleScreen(); // Start with the idle screen
}

void loop() {
  TSPoint p = ts.getPoint();

  // if sharing pins, you\\'ll need to disable the TFT to get good readings
  pinMode(XM, OUTPUT);
  pinMode(YP, OUTPUT);

  // Scale pressure to 0-1000
  if (p.z > MINPRESSURE && p.z < MAXPRESSURE) {
    // Scale x and y to the screen size
    p.x = map(p.x, TS_MINX, TS_MAXX, 0, tft.width());
    p.y = map(p.y, TS_MINY, TS_MAXY, 0, tft.height());

    // Handle touch based on current UI state
    switch (currentUIState) {
      case STATE_IDLE:
        // Check if the \"Start Verification\" button is pressed
        if (p.x > 50 && p.x < 270 && p.y > 180 && p.y < 230) { 
          Serial.println("Start Verification button pressed!");
          currentUIState = STATE_FACE_SCANNING;
          drawFaceScanningScreen();
          // In a real scenario, trigger camera capture here
          // For simulation, we\\'ll immediately call verifyStudentFace with a dummy ID
          delay(2000); // Simulate scanning time
          verifyStudentFace("STU001"); // Use a dummy student ID for testing
        }
        break;
      case STATE_VERIFIED:
      case STATE_ERROR:
        // After a success or error, return to idle after a delay or touch
        delay(3000); // Display message for 3 seconds
        currentUIState = STATE_IDLE;
        drawIdleScreen();
        break;
      default:
        // No touch interaction for other states for now
        break;
    }
  }

  delay(100); // Small delay to prevent continuous readings
}

// --- UI Drawing Functions (from sva_terminal_ui.ino) ---
void drawIdleScreen() {
  tft.fillScreen(ILI9341_BLACK);
  tft.setCursor(0, 0);
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(3);
  tft.setTextWrap(true);
  tft.setCursor(tft.width() / 2 - (tft.textWidth("Student Verification") / 2), 50);
  tft.print("Student Verification");

  tft.setTextSize(2);
  tft.setCursor(tft.width() / 2 - (tft.textWidth("Please position your face") / 2), 120);
  tft.print("Please position your face");
  tft.setCursor(tft.width() / 2 - (tft.textWidth("for verification") / 2), 140);
  tft.print("for verification");

  // Draw \"Start Verification\" button
  tft.fillRect(50, 180, 220, 50, ILI9341_BLUE); // x, y, width, height, color
  tft.drawRect(50, 180, 220, 50, ILI9341_WHITE); // Border
  tft.setTextSize(2);
  tft.setTextColor(ILI9341_WHITE);
  tft.setCursor(tft.width() / 2 - (tft.textWidth("Start Verification") / 2), 195);
  tft.print("Start Verification");
}

void drawFaceScanningScreen() {
  tft.fillScreen(ILI9341_BLACK);
  tft.setCursor(0, 0);
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(3);
  tft.setTextWrap(true);
  tft.setCursor(tft.width() / 2 - (tft.textWidth("Scanning Face...") / 2), 100);
  tft.print("Scanning Face...");
  // Add a simple animation or icon here later
}

void drawStudentInfoScreen(String name, String studentId, String department, String courses) {
  tft.fillScreen(ILI9341_BLACK);
  tft.setCursor(0, 0);
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);
  tft.setTextWrap(true);

  tft.setCursor(10, 20);
  tft.print("Name: " + name);
  tft.setCursor(10, 50);
  tft.print("ID: " + studentId);
  tft.setCursor(10, 80);
  tft.print("Dept: " + department);
  tft.setCursor(10, 110);
  tft.print("Courses: " + courses);

  tft.setTextSize(2);
  tft.setCursor(tft.width() / 2 - (tft.textWidth("Please scan your fingerprint") / 2), 180);
  tft.print("Please scan your fingerprint");
  tft.setCursor(tft.width() / 2 - (tft.textWidth("to confirm.") / 2), 200);
  tft.print("to confirm.");
}

void drawFingerprintScanningScreen() {
  tft.fillScreen(ILI9341_BLACK);
  tft.setCursor(0, 0);
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(3);
  tft.setTextWrap(true);
  tft.setCursor(tft.width() / 2 - (tft.textWidth("Place your finger") / 2), 100);
  tft.print("Place your finger");
  tft.setCursor(tft.width() / 2 - (tft.textWidth("on the sensor.") / 2), 130);
  tft.print("on the sensor.");
  // Add fingerprint icon later
}

void drawSuccessScreen(String message) {
  tft.fillScreen(ILI9341_BLACK);
  tft.setCursor(0, 0);
  tft.setTextColor(ILI9341_GREEN);
  tft.setTextSize(4);
  tft.setTextWrap(true);
  tft.setCursor(tft.width() / 2 - (tft.textWidth("VERIFIED") / 2), 80);
  tft.print("VERIFIED");

  tft.setTextSize(2);
  tft.setTextColor(ILI9341_WHITE);
  tft.setCursor(tft.width() / 2 - (tft.textWidth(message) / 2), 150);
  tft.print(message);
  // Add checkmark icon later
}

void drawErrorScreen(String errorMessage) {
  tft.fillScreen(ILI9341_BLACK);
  tft.setCursor(0, 0);
  tft.setTextColor(ILI9341_RED);
  tft.setTextSize(4);
  tft.setTextWrap(true);
  tft.setCursor(tft.width() / 2 - (tft.textWidth("ERROR") / 2), 80);
  tft.print("ERROR");

  tft.setTextSize(2);
  tft.setTextColor(ILI9341_WHITE);
  tft.setCursor(tft.width() / 2 - (tft.textWidth(errorMessage) / 2), 150);
  tft.print(errorMessage);
  // Add cross icon later
}

// --- ESP Communication Functions (from sva_firebase_integration.ino) ---
String sendATCommand(String command, const int timeout) {
  Serial.print("Sending: ");
  Serial.println(command);
  ESP_SERIAL.println(command);

  String response = "";
  long int time = millis();
  while ((time + timeout) > millis()) {
    while (ESP_SERIAL.available()) {
      response += (char)ESP_SERIAL.read();
    }
  }
  Serial.print("Response: ");
  Serial.println(response);
  return response;
}

String sendJsonPostRequest(String url, String jsonPayload) {
  Serial.println("\nSending POST request to: " + url);
  Serial.println("Payload: " + jsonPayload);

  // Set URL
  String urlCmd = "AT+HTTPURL=\"" + url + "\"";
  sendATCommand(urlCmd, 1000);

  // Set Content-Type header
  sendATCommand("AT+HTTPHEADER=Content-Type: application/json", 1000);

  // Send POST request with payload
  String postCmd = "AT+HTTPCPOST=\"" + jsonPayload + "\"";
  String response = sendATCommand(postCmd, 10000); // Adjust timeout as needed
  return response;
}

String extractJsonBody(String httpResponse) {
  // Look for the start of the JSON body, which typically follows a line like \"+HTTPCPOST:0,200,length\"
  // or just after the HTTP headers if no length is provided.
  // This parsing can be complex and might need refinement based on actual ESP firmware output.
  int jsonStartIndex = httpResponse.indexOf("{");
  if (jsonStartIndex == -1) {
    return ""; // No JSON found
  }
  return httpResponse.substring(jsonStartIndex);
}

// --- Wi-Fi Connectivity Function ---
void connectWifi() {
  Serial.println("\nConnecting ESP module to Wi-Fi...");

  // Test AT command communication
  sendATCommand("AT", 1000); // Send AT, wait 1 second for OK

  // Set ESP to Wi-Fi Station mode (client mode)
  sendATCommand("AT+CWMODE=1", 1000);

  // Connect to Wi-Fi network
  String cmd = "AT+CWJAP=\"" + WIFI_SSID + "\",\"" + WIFI_PASSWORD + "\"";
  sendATCommand(cmd, 10000); // Wait up to 10 seconds for connection

  // Check IP address (optional)
  sendATCommand("AT+CIFSR", 1000);

  Serial.println("Wi-Fi connection attempt complete.");
}

// --- Firebase Integration Functions (from sva_firebase_integration.ino) ---
void verifyStudentFace(String studentId) {
  // Create JSON payload
  DynamicJsonDocument doc(100); // Adjust size as needed
  doc["student_id"] = studentId;
  String jsonOutput;
  serializeJson(doc, jsonOutput);

  String url = BACKEND_BASE_URL + "/verify-face";
  String httpResponse = sendJsonPostRequest(url, jsonOutput);

  String jsonBody = extractJsonBody(httpResponse);
  if (jsonBody.length() > 0) {
    Serial.println("Parsing JSON response:");
    Serial.println(jsonBody);

    DynamicJsonDocument responseDoc(512); // Adjust size as needed
    DeserializationError error = deserializeJson(responseDoc, jsonBody);

    if (error) {
      Serial.print(F("deserializeJson() failed: "));
      Serial.println(error.f_str());
      currentUIState = STATE_ERROR;
      drawErrorScreen("Data Error");
      return;
    }

    bool verified = responseDoc["verified"];
    currentStudentId = responseDoc["student"]["student_id"].as<String>();
    currentStudentName = responseDoc["student"]["name"].as<String>();
    currentStudentDepartment = responseDoc["student"]["department"].as<String>();
    // Assuming courses are returned as a comma-separated string or array
    // For simplicity, let\\'s assume a single course for now or concatenate if array
    currentStudentCourses = "CS101"; // Placeholder

    if (verified) {
      currentUIState = STATE_STUDENT_INFO;
      drawStudentInfoScreen(currentStudentName, currentStudentId, currentStudentDepartment, currentStudentCourses);
      // Now wait for fingerprint scan
    } else {
      currentUIState = STATE_ERROR;
      drawErrorScreen("Face Not Recognized");
    }

  } else {
    Serial.println("No JSON response received or failed to extract.");
    currentUIState = STATE_ERROR;
    drawErrorScreen("Network Error");
  }
}

void verifyStudentFingerprint(String studentId, int fingerprintTemplateId) {
  // Create JSON payload
  DynamicJsonDocument doc(150); // Adjust size as needed
  doc["student_id"] = studentId;
  doc["fingerprint_template_id"] = fingerprintTemplateId;
  String jsonOutput;
  serializeJson(doc, jsonOutput);

  String url = BACKEND_BASE_URL + "/verify-fingerprint";
  String httpResponse = sendJsonPostRequest(url, jsonOutput);

  String jsonBody = extractJsonBody(httpResponse);
  if (jsonBody.length() > 0) {
    Serial.println("Parsing JSON response for fingerprint verification:");
    Serial.println(jsonBody);

    DynamicJsonDocument responseDoc(512); // Adjust size as needed
    DeserializationError error = deserializeJson(responseDoc, jsonBody);

    if (error) {
      Serial.print(F("deserializeJson() failed: "));
      Serial.println(error.f_str());
      currentUIState = STATE_ERROR;
      drawErrorScreen("Data Error");
      return;
    }

    bool verified = responseDoc["verified"];

    if (verified) {
      // Assuming we have currentCourseId from a previous step (e.g., from exam-today API)
      // For now, use a dummy course ID
      currentCourseId = "COURSE001"; 
      currentCourseName = "Introduction to CS"; // Placeholder

      logAttendance(currentStudentId, currentCourseId, "face_and_fingerprint", "present", "Verified by both");
      currentUIState = STATE_VERIFIED;
      drawSuccessScreen("Welcome, " + currentStudentName + "!");
    } else {
      currentUIState = STATE_ERROR;
      drawErrorScreen("Fingerprint Mismatch");
    }

  } else {
    Serial.println("No JSON response received or failed to extract.");
    currentUIState = STATE_ERROR;
    drawErrorScreen("Network Error");
  }
}

void logAttendance(String studentId, String courseId, String verificationMethod, String status, String notes) {
  // Create JSON payload
  DynamicJsonDocument doc(256); // Adjust size as needed
  doc["student_id"] = studentId;
  doc["course_id"] = courseId;
  doc["verification_method"] = verificationMethod;
  doc["status"] = status;
  doc["notes"] = notes;
  String jsonOutput;
  serializeJson(doc, jsonOutput);

  String url = BACKEND_BASE_URL + "/log-attendance";
  String httpResponse = sendJsonPostRequest(url, jsonOutput);

  String jsonBody = extractJsonBody(httpResponse);
  if (jsonBody.length() > 0) {
    Serial.println("Parsing JSON response for attendance logging:");
    Serial.println(jsonBody);

    DynamicJsonDocument responseDoc(512); // Adjust size as needed
    DeserializationError error = deserializeJson(responseDoc, jsonBody);

    if (error) {
      Serial.print(F("deserializeJson() failed: "));
      Serial.println(error.f_str());
      // Handle JSON parsing error, but don\\'t change UI state here, as verification already happened
      return;
    }

    bool success = responseDoc["success"];
    String message = responseDoc["message"].as<String>();

    Serial.print("Attendance Log Result: ");
    Serial.println(success ? "Success" : "Failed");
    Serial.print("Message: ");
    Serial.println(message);

  } else {
    Serial.println("No JSON response received or failed to extract.");
  }
}


