#include <Wire.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <math.h>
#include "controller.h"
#include "motion_reaction.h"

Adafruit_SH1106G display(128, 64, &Wire, -1, 500000, 100000);
WebServer server(80);
const char *AP_NAME = "Robot Face";
const char *AP_PASSWORD = "aiman1234";
const char *faces[] = {"neutral", "happy", "sleepy", "angry", "curious", "love", "laughing", "surprised", "wink", "shy", "cool", "sad", "scared", "dizzy", "excited", "offline"};
#include "face_renderer.h"
const size_t FACE_COUNT = sizeof(faces) / sizeof(faces[0]);
int face = 0;
float speed = 1, phase = 0;
bool paused = false, photoMode = false, oledReady = false;
bool screenOn = true, autoMode = false;
uint32_t autoElapsed = 0, autoWait = 5000;
uint32_t lastFrame = 0, lastTick = 0, blinkAt = 0;
bool manualBlink = false;
uint8_t photo[1024], incoming[1024];
size_t received = 0;
bool uploadValid = false, uploadComplete = false;
const int PIR_PIN = 4;
PIRReaction pir;
bool motionEnabled = false, manualHold = false;
uint32_t manualSelectedAt = 0;

void drawEyes(bool blinkNow) {
  int reaction = pir.mood(millis());
  if (reaction >= 0) drawMotionGreeting(reaction, pir.elapsed(millis()) * .001f * speed);
  else drawRobotFace(motionEnabled && !manualHold && !autoMode ? 0 : face, phase, blinkNow);
}

void state() {
  String json = "{\"face\":\"";
  json += photoMode ? "photo" : faces[motionEnabled && !manualHold && !autoMode ? 0 : face];
  json += "\",\"speed\":" + String(speed, 2);
  json += ",\"paused\":"; json += paused ? "true" : "false";
  json += ",\"screenOn\":"; json += screenOn ? "true" : "false";
  json += ",\"autoMode\":"; json += autoMode ? "true" : "false";
  json += ",\"oledReady\":"; json += oledReady ? "true" : "false";
  json += ",\"motionEnabled\":"; json += motionEnabled ? "true" : "false";
  json += ",\"motionHigh\":"; json += pir.raw ? "true" : "false";
  json += ",\"warmingUp\":" + String(pir.warmupSeconds(millis()));
  int reaction = pir.mood(millis());
  json += ",\"reaction\":\""; json += reaction < 0 ? "none" : faces[reaction];
  json += "\"}";
  server.send(200, "application/json", json);
}

void control() {
  int newFace = face;
  if (server.hasArg("face")) {
    newFace = -1;
    for (int i = 0; i < FACE_COUNT; ++i) if (server.arg("face") == faces[i]) newFace = i;
    if (server.arg("face") == "auto") newFace = random(FACE_COUNT);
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
  if (server.hasArg("screen") && server.arg("screen") != "0" && server.arg("screen") != "1") {
    server.send(400, "text/plain", "Invalid screen setting"); return;
  }
  if (!oledReady) { server.send(503, "text/plain", "OLED not detected; check wiring"); return; }
  if (server.hasArg("motion") && server.arg("motion") != "0" && server.arg("motion") != "1") {
    server.send(400, "text/plain", "Invalid motion setting"); return;
  }
  if (server.hasArg("motion")) motionEnabled = server.arg("motion") == "1";
  if (server.hasArg("face")) {
    face = newFace; photoMode = false; pir.active = false;
    autoMode = server.arg("face") == "auto"; autoElapsed = 0; autoWait = random(4000, 8001);
    manualHold = true; manualSelectedAt = millis();
  }
  speed = newSpeed;
  if (server.hasArg("paused")) paused = server.arg("paused") == "1";
  if (paused || !motionEnabled) pir.active = false;
  if (server.hasArg("screen")) {
    screenOn = server.arg("screen") == "1";
    if (screenOn) {
      if (photoMode) { display.clearDisplay(); display.drawBitmap(0, 0, photo, 128, 64, SH110X_WHITE); display.display(); }
      else drawEyes(false);
      display.oled_command(SH110X_DISPLAYON);
    } else { pir.active = false; display.oled_command(SH110X_DISPLAYOFF); }
  }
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
  pinMode(PIR_PIN, INPUT_PULLDOWN);
  pir.begin(millis());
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
    autoMode = false; autoElapsed = 0;
    pir.active = false;
    if (screenOn) { display.clearDisplay(); display.drawBitmap(0, 0, photo, 128, 64, SH110X_WHITE); display.display(); }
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
  if (manualHold && now - manualSelectedAt >= 10000) manualHold = false;
  pir.tick(now, digitalRead(PIR_PIN) == HIGH, motionEnabled, paused || photoMode || manualHold || !screenOn || autoMode);
  if (!paused && screenOn) { phase += min(elapsed, (uint32_t)100) * .001f * speed; if (phase > 628.318f) phase -= 628.318f; }
  if (autoMode && screenOn && !paused && !photoMode) {
    autoElapsed += min(elapsed, (uint32_t)100);
    if (autoElapsed >= autoWait) {
      // Offset from 1..N-1 guarantees a different expression each time.
      face = (face + 1 + random(FACE_COUNT - 1)) % FACE_COUNT;
      autoElapsed = 0; autoWait = random(4000, 8001);
    }
  }
  if (manualBlink && now - blinkAt >= 180) manualBlink = false;
  if (oledReady && screenOn && !photoMode && now - lastFrame >= 33) {
    lastFrame = now;
    drawEyes(manualBlink || (!paused && fmodf(phase, 4.0f) > 3.84f));
  }
  delay(1);
}

