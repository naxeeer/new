// sva_terminal_ui.ino
// Arduino UI Development for SVA Terminal

#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <TouchScreen.h>

// These are the pins for the UNO, MEGA, etc. You can use any pins
#define TFT_CS   10
#define TFT_DC   9
#define TFT_RST  8  // Or set to -1 and connect to Arduino RESET pin

// For the 2.8" TFT Touch Shield v2, the pins are not configurable
// The shield uses hardware SPI, plus #9 for DC and #10 for CS
// The pin for RESET is not connected to the Arduino RESET pin, so we need to use a pin

Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);

// Touchscreen pins
#define YP A3  // must be an analog pin, use A3 for 2.8" touch shield
#define XM A2  // must be an analog pin, use A2 for 2.8" touch shield
#define YM 9   // can be a digital pin, use 9 for 2.8" touch shield
#define XP 8   // can be a digital pin, use 8 for 2.8" touch shield

// Calibrated values for the touchscreen. These may vary for your screen.
// Run the TouchScreen_Calibr_native example to get your own values.
#define TS_MINX 150
#define TS_MINY 120
#define TS_MAXX 920
#define TS_MAXY 940

// For better pressure sensitivity, use a higher resistance value
#define MINPRESSURE 10
#define MAXPRESSURE 1000

TouchScreen ts = TouchScreen(XP, YP, XM, YM, 300);

void setup() {
  Serial.begin(115200);
  tft.begin();
  tft.setRotation(3); // Adjust as needed for landscape or portrait
  
  drawIdleScreen();
}

void loop() {
  TSPoint p = ts.getPoint();

  // if sharing pins, you'll need to disable the TFT to get good readings
  pinMode(XM, OUTPUT);
  pinMode(YP, OUTPUT);

  // Scale pressure to 0-1000
  if (p.z > MINPRESSURE && p.z < MAXPRESSURE) {
    // Scale x and y to the screen size
    p.x = map(p.x, TS_MINX, TS_MAXX, 0, tft.width());
    p.y = map(p.y, TS_MINY, TS_MAXY, 0, tft.height());

    // Check if the 


    // Check if the "Start Verification" button is pressed
    if (p.x > 50 && p.x < 270 && p.y > 180 && p.y < 230) { // Example coordinates for a button
      Serial.println("Start Verification button pressed!");
      // In a real scenario, this would trigger the next screen/action
      delay(200); // Debounce
    }
  }

  delay(100); // Small delay to prevent continuous readings
}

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

  // Draw 


  // Draw "Start Verification" button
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

