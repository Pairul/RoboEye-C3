
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <math.h>

Adafruit_SH1106G display(
  128, 64, &Wire, -1, 400000, 100000
);

float eyeX = 0;
float eyeY = 0;
float eyeH = 42;

void drawEyes() {
  display.clearDisplay();

  int h = round(eyeH);
  int y = round((64 - h) / 2.0 + eyeY);
  int radius = min(10, h / 2);

  display.fillRoundRect(
    round(19 + eyeX), y,
    36, h, radius, SH110X_WHITE
  );

  display.fillRoundRect(
    round(73 + eyeX), y,
    36, h, radius, SH110X_WHITE
  );

  display.display();
}

void animate(float targetX, float targetY,
             float targetH, int duration) {

  float startX = eyeX;
  float startY = eyeY;
  float startH = eyeH;

  unsigned long start = millis();

  while (true) {
    float t = min(1.0f,
      (millis() - start) / (float)duration);

    // Smooth acceleration and deceleration
    float ease = t * t * (3.0 - 2.0 * t);

    eyeX = startX + (targetX - startX) * ease;
    eyeY = startY + (targetY - startY) * ease;
    eyeH = startH + (targetH - startH) * ease;

    drawEyes();

    if (t >= 1.0) break;

    delay(2);
  }
}

void blink() {
  animate(eyeX, eyeY, 3, 100);
  delay(35);
  animate(eyeX, eyeY, 42, 140);
}

void setup() {
  Wire.begin(6, 7);

  if (!display.begin(0x3C, true)) {
    while (true) delay(100);
  }

  drawEyes();
}

void loop() {
  delay(random(800, 2000));

  blink();

  // Look left
  animate(-12, -3, 42, 350);
  delay(random(500, 1200));

  // Look right
  animate(12, 0, 42, 450);
  delay(random(500, 1200));

  blink();

  // Look up
  animate(0, -7, 42, 350);
  delay(800);

  // Look down
  animate(0, 7, 42, 350);
  delay(800);

  // Return to centre
  animate(0, 0, 42, 350);
}
