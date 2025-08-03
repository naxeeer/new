// sva_firebase_integration.ino
// Arduino Firebase Integration for SVA Terminal

#include <ArduinoJson.h>

#define ESP_SERIAL Serial1 // Use Serial1 for communication with ESP module

// Replace with the actual URL of your Flask backend
const String BACKEND_BASE_URL = "http://localhost:5000/api"; 

void setup() {
  Serial.begin(115200);   // Initialize serial communication with computer (for debugging)
  ESP_SERIAL.begin(115200); // Initialize serial communication with ESP module

  Serial.println("\nSVA Firebase Integration Sketch Started.");
  Serial.println("Ensure ESP module is connected to Wi-Fi.");

  // Example usage: (You would call these functions based on UI interaction or sensor input)
  // verifyStudentFace("STU001");
  // verifyStudentFingerprint("STU001", 1);
  // logAttendance("STU001", "COURSE001", "face_and_fingerprint", "present", "Verified by both");
}

void loop() {
  // Echo any data from ESP to Serial Monitor
  while (ESP_SERIAL.available()) {
    Serial.write(ESP_SERIAL.read());
  }
}

// Function to send AT commands and print response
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

// Function to send HTTP POST request with JSON payload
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

// Function to parse HTTP response and extract JSON body
String extractJsonBody(String httpResponse) {
  // Look for the start of the JSON body, which typically follows a line like "+HTTPCPOST:0,200,length"
  // or just after the HTTP headers if no length is provided.
  // This parsing can be complex and might need refinement based on actual ESP firmware output.
  int jsonStartIndex = httpResponse.indexOf("{");
  if (jsonStartIndex == -1) {
    return ""; // No JSON found
  }
  return httpResponse.substring(jsonStartIndex);
}

// Function to verify student face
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
      // Handle JSON parsing error
      return;
    }

    bool verified = responseDoc["verified"];
    String studentName = responseDoc["student"]["name"].as<String>();

    Serial.print("Verification Result: ");
    Serial.println(verified ? "Verified" : "Not Verified");
    Serial.print("Student Name: ");
    Serial.println(studentName);

    // You can now use 'verified' and 'studentName' to update the UI
    if (verified) {
      // Call drawStudentInfoScreen or drawSuccessScreen
    } else {
      // Call drawErrorScreen
    }

  } else {
    Serial.println("No JSON response received or failed to extract.");
    // Handle no response or invalid response
  }
}

// Placeholder for verifyStudentFingerprint
void verifyStudentFingerprint(String studentId, int fingerprintTemplateId) {
  Serial.println("\nCalling verifyStudentFingerprint (not yet implemented fully)");
  // Similar logic to verifyStudentFace, but with different endpoint and payload
}

// Placeholder for logAttendance
void logAttendance(String studentId, String courseId, String verificationMethod, String status, String notes) {
  Serial.println("\nCalling logAttendance (not yet implemented fully)");
  // Similar logic to verifyStudentFace, but with different endpoint and payload
}




// Function to verify student fingerprint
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
      // Handle JSON parsing error
      return;
    }

    bool verified = responseDoc["verified"];
    String studentName = responseDoc["student"]["name"].as<String>();

    Serial.print("Fingerprint Verification Result: ");
    Serial.println(verified ? "Verified" : "Not Verified");
    Serial.print("Student Name: ");
    Serial.println(studentName);

    // You can now use 'verified' and 'studentName' to update the UI
    if (verified) {
      // Call drawStudentInfoScreen or drawSuccessScreen
    } else {
      // Call drawErrorScreen
    }

  } else {
    Serial.println("No JSON response received or failed to extract.");
    // Handle no response or invalid response
  }
}




// Function to log attendance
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
      // Handle JSON parsing error
      return;
    }

    bool success = responseDoc["success"];
    String message = responseDoc["message"].as<String>();

    Serial.print("Attendance Log Result: ");
    Serial.println(success ? "Success" : "Failed");
    Serial.print("Message: ");
    Serial.println(message);

    // You can now use 'success' and 'message' to update the UI
    if (success) {
      // Call drawSuccessScreen
    } else {
      // Call drawErrorScreen
    }

  } else {
    Serial.println("No JSON response received or failed to extract.");
    // Handle no response or invalid response
  }
}


