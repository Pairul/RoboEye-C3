#include <Wire.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <math.h>
#include "controller.h"

Adafruit_SH1106G display(128, 64, &Wire, -1, 500000, 100000);
WebServer server(80);
const char *AP_NAME = "testing";
const char *AP_PASSWORD = "aiman1234";
const char *faces[] = {"neutral", "happy", "sleepy", "angry", "curious", "love"};
int face = 0;
float speed = 1, phase = 0;
bool paused = false, photoMode = false, oledReady = false;
uint32_t lastFrame = 0, lastTick = 0, blinkAt = 0;
bool manualBlink = false;
uint8_t photo[1024], incoming[1024];
size_t received = 0;
bool uploadValid = false, uploadComplete = false;

void drawEyes(bool blinkNow) {
  display.clearDisplay();
  int dx = roundf(sinf(phase * 0.65f) * 10);
  int dy = roundf(sinf(phase * 0.4f) * 4);
  for (int i = 0; i < 2; ++i) {
    int x = 19 + 54 * i + dx;
    if (blinkNow) { display.fillRoundRect(x, 30 + dy, 36, 3, 1, SH110X_WHITE); continue; }
    if (face == 1) {
      display.fillCircle(x + 18, 34 + dy, 17, SH110X_WHITE);
      display.fillCircle(x + 18, 40 + dy, 14, SH110X_BLACK);
      display.fillRect(x, 35 + dy, 37, 25, SH110X_BLACK);
    } else if (face == 5) {
      display.fillCircle(x + 9, 25 + dy, 9, SH110X_WHITE);
      display.fillCircle(x + 26, 25 + dy, 9, SH110X_WHITE);
      display.fillTriangle(x, 27 + dy, x + 35, 27 + dy, x + 18, 49 + dy, SH110X_WHITE);
    } else {
      int h = face == 2 ? 9 : (face == 4 && i == 1 ? 25 : 42);
      int y = (64 - h) / 2 + dy;
      display.fillRoundRect(x, y, 36, h, min(10, h / 2), SH110X_WHITE);
      if (face == 3) {
        if (i == 0) display.fillTriangle(x, y, x + 36, y, x + 36, y + 18, SH110X_BLACK);
        else display.fillTriangle(x, y, x + 36, y, x, y + 18, SH110X_BLACK);
      }
    }
  }
  display.display();
}

void state() {
  String json = "{\"face\":\"";
  json += photoMode ? "photo" : faces[face];
  json += "\",\"speed\":" + String(speed, 2);
  json += ",\"paused\":"; json += paused ? "true" : "false";
  json += ",\"oledReady\":"; json += oledReady ? "true}" : "false}";
  server.send(200, "application/json", json);
}

void control() {
  int newFace = face;
  if (server.hasArg("face")) {
    newFace = -1;
    for (int i = 0; i < 6; ++i) if (server.arg("face") == faces[i]) newFace = i;
    if (newFace < 0) { server.send(400, "text/plain", "Unknown face"); return; }
  }
  float newSpeed = speed;
  if (server.hasArg("speed")) {
    String raw = server.arg("speed"); char *end;
    newSpeed = strtof(raw.c_str(), &end);
    if (end == raw.c_str() || *end || !isfinite(newSpeed) || newSpeed < .25f || newSpeed > 3) {
      server.send(400, "text/plain", "Speed must be 0.25 to 3"); return;
    }
  }
  if (server.hasArg("paused") && server.arg("paused") != "0" && server.arg("paused") != "1") {
    server.send(400, "text/plain", "Invalid pause value"); return;
  }
  if (!oledReady) { server.send(503, "text/plain", "OLED not detected; check wiring"); return; }
  if (server.hasArg("face")) { face = newFace; photoMode = false; }
  speed = newSpeed;
  if (server.hasArg("paused")) paused = server.arg("paused") == "1";
  if (server.hasArg("blink") && !photoMode) { blinkAt = millis(); manualBlink = true; }
  state();
}

void uploadFrame() {
  HTTPUpload &u = server.upload();
  if (u.status == UPLOAD_FILE_START) {
    // One file per request; do not accept an extra file after a completed one.
    if (uploadComplete) { uploadValid = false; return; }
    received = 0; uploadValid = true;
  } else if (u.status == UPLOAD_FILE_WRITE) {
    if (!uploadValid) return;
    if (received + u.currentSize > sizeof(incoming)) { uploadValid = false; return; }
    memcpy(incoming + received, u.buf, u.currentSize); received += u.currentSize;
  } else if (u.status == UPLOAD_FILE_END) {
    uploadComplete = true;
    uploadValid = uploadValid && received == sizeof(incoming) && u.totalSize == sizeof(incoming);
  } else if (u.status == UPLOAD_FILE_ABORTED) { uploadValid = false; uploadComplete = false; received = 0; }
}

void setup() {
  Serial.begin(115200);
  Wire.begin(6, 7);
  oledReady = display.begin(0x3C, true);
  WiFi.mode(WIFI_AP);
  if (!WiFi.softAP(AP_NAME, AP_PASSWORD)) Serial.println("Wi-Fi AP failed to start");
  Serial.print("Controller: http://"); Serial.println(WiFi.softAPIP());
  server.on("/", HTTP_GET, []() { server.send_P(200, "text/html; charset=utf-8", CONTROLLER_HTML); });
  server.on("/api/state", HTTP_GET, state);
  server.on("/api/control", HTTP_POST, control);
  server.on("/api/photo", HTTP_POST, []() {
    bool valid = uploadValid && uploadComplete && received == sizeof(incoming);
    uploadValid = false; uploadComplete = false; received = 0;
    if (!valid) { server.send(400, "text/plain", "Expected one 1024-byte monochrome frame"); return; }
    if (!oledReady) { server.send(503, "text/plain", "OLED not detected"); return; }
    memcpy(photo, incoming, sizeof(photo));
    photoMode = true;
    display.clearDisplay(); display.drawBitmap(0, 0, photo, 128, 64, SH110X_WHITE); display.display();
    state();
  }, uploadFrame);
  server.onNotFound([]() { server.send(404, "text/plain", "Not found"); });
  server.begin();
  if (oledReady) drawEyes(false);
  lastTick = millis();
}

void loop() {
  server.handleClient();
  uint32_t now = millis(), elapsed = now - lastTick; lastTick = now;
  if (!paused) { phase += min(elapsed, (uint32_t)100) * .001f * speed; if (phase > 628.318f) phase -= 628.318f; }
  if (manualBlink && now - blinkAt >= 180) manualBlink = false;
  if (oledReady && !photoMode && now - lastFrame >= 33) {
    lastFrame = now;
    drawEyes(manualBlink || (!paused && fmodf(phase, 4.0f) > 3.84f));
  }
  delay(1);
}
