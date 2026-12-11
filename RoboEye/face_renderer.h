#pragma once
// Draw directly with Adafruit GFX primitives; no bitmap assets or extra libraries.
void faceCurve(int cx, int cy, int width, int depth, bool smile) {
  for (int x = -width / 2; x < width / 2; ++x) {
    float a = 2.0f * x / width, b = 2.0f * (x + 1) / width;
    int y1 = roundf(depth * (1 - a * a));
    int y2 = roundf(depth * (1 - b * b));
    if (!smile) { y1 = -y1; y2 = -y2; }
    display.drawLine(cx + x, cy + y1, cx + x + 1, cy + y2, SH110X_WHITE);
    display.drawLine(cx + x, cy + y1 + 1, cx + x + 1, cy + y2 + 1, SH110X_WHITE);
  }
}

void drawRobotFace(int mood, float motion, bool blinkNow, bool present = true) {
  display.clearDisplay();
  int dx = roundf(sinf(motion * .65f) * 4), dy = roundf(sinf(motion * .4f) * 2);
  float beat = sinf(motion * 5.0f);
  // Every animation uses the shared phase, so speed and pause affect all details.
  switch (mood) {
    case 1: dy = -roundf(fabsf(beat) * 5); dx = roundf(sinf(motion * 2) * 2); break;
    case 2: dy = roundf(sinf(motion * 1.3f) * 3); break;
    case 3: dx = roundf(sinf(motion * 14) * 2); break;
    case 4: dx = roundf(sinf(motion * 1.8f) * 7); break;
    case 5: dy = -roundf((beat + 1) * 1.5f); break;
    case 6: dy = roundf(sinf(motion * 10) * 3); break;
    case 7: dy = -roundf((sinf(motion * 3) + 1) * 2); break;
    case 8: dx = roundf(sinf(motion * 2) * 3); break;
    case 9: dx = roundf(sinf(motion * 1.8f) * 4); dy = 2; break;
    case 10: dx = roundf(sinf(motion * 2) * 4); break;
    case 11: dy = roundf(sinf(motion * 1.4f) * 2); break;
    case 12: dx = roundf(sinf(motion * 20) * 2); break;
    case 13: dx = roundf(sinf(motion * 3) * 4); dy = roundf(cosf(motion * 3) * 2); break;
    case 14: dy = -roundf(fabsf(sinf(motion * 7)) * 5); dx = roundf(sinf(motion * 4) * 3); break;
    case 15: dx = 0; dy = 0; break;
  }
  int smileDepth = 6 + roundf((beat + 1) * 1.5f);
  int openMouth = 9 + roundf((beat + 1) * 3);
  int mouthX = 64 + dx, mouthY = 46 + dy;
  for (int i = 0; i < 2; ++i) {
    int cx = 38 + 52 * i + dx, cy = 24 + dy;
    if (blinkNow || (mood == 8 && i == 1 && fmodf(motion, 2.6f) < .65f)) {
      display.fillRoundRect(cx - 11, cy, 22, 3, 1, SH110X_WHITE);
    } else if (mood == 1 || mood == 6 || mood == 9 || mood == 14) {
      faceCurve(cx, cy + 2, 23, 7 + roundf((beat + 1) * 1.5f), false);
    } else if (mood == 2) {
      display.fillRoundRect(cx - 11, cy, 22, 3, 1, SH110X_WHITE);
    } else if (mood == 5) {
      int pulse = roundf((beat + 1) * 1.5f);
      display.fillCircle(cx - 5, cy - 3, 5 + pulse, SH110X_WHITE);
      display.fillCircle(cx + 5, cy - 3, 5 + pulse, SH110X_WHITE);
      display.fillTriangle(cx - 10 - pulse, cy - 1, cx + 10 + pulse, cy - 1, cx, cy + 10 + pulse, SH110X_WHITE);
    } else if (mood == 13) {
      // A small spiral in each eye.
      int px = cx, py = cy;
      for (int j = 1; j <= 50; ++j) {
        float angle = j * .25f + motion * 3, radius = j * .21f;
        int x = cx + roundf(cosf(angle) * radius), y = cy + roundf(sinf(angle) * radius);
        display.drawLine(px, py, x, y, SH110X_WHITE); px = x; py = y;
      }
    } else if (mood == 15) {
      display.drawLine(cx - 9, cy - 9, cx + 9, cy + 9, SH110X_WHITE);
      display.drawLine(cx - 9, cy + 9, cx + 9, cy - 9, SH110X_WHITE);
      display.drawLine(cx - 8, cy - 9, cx + 10, cy + 9, SH110X_WHITE);
      display.drawLine(cx - 8, cy + 9, cx + 10, cy - 9, SH110X_WHITE);
    } else {
      int h = (mood == 4 && i == 1) ? 14 + roundf(beat * 3) : (mood == 10 ? 13 : 22);
      display.fillRoundRect(cx - 11, cy - h / 2, 22, h, 5, SH110X_WHITE);
      if (mood == 7 || mood == 12) display.fillCircle(cx, cy, 4, SH110X_BLACK);
      if (mood == 3) {
        if (i == 0) display.fillTriangle(cx - 12, cy - 12, cx + 12, cy - 12, cx + 12, cy, SH110X_BLACK);
        else display.fillTriangle(cx - 12, cy - 12, cx + 12, cy - 12, cx - 12, cy, SH110X_BLACK);
      }
      if (mood == 11) display.drawLine(cx - 11, cy - 15 + (i ? 0 : 4), cx + 11, cy - 15 + (i ? 4 : 0), SH110X_WHITE);
    }
  }
  switch (mood) {
    case 1: case 5: case 8: case 9: faceCurve(mouthX, mouthY, 30, smileDepth, true); break;
    case 6: case 14:
      display.fillRoundRect(mouthX - 13, mouthY - 3, 26, openMouth, 4, SH110X_WHITE);
      display.fillRect(mouthX - 10, mouthY - 1, 20, 3, SH110X_BLACK); break;
    case 7: case 12: {
      int radius = 5 + roundf((beat + 1) * 1.5f);
      display.drawCircle(mouthX, mouthY + 3, radius, SH110X_WHITE);
      display.drawCircle(mouthX, mouthY + 3, radius - 1, SH110X_WHITE); break;
    }
    case 3: case 11: faceCurve(mouthX, mouthY + 7, 25, 6, false); break;
    case 4: display.drawLine(mouthX - 9, mouthY + 4, mouthX + 10, mouthY, SH110X_WHITE); break;
    case 13:
      for (int x = -12; x < 12; x += 6) { display.drawLine(mouthX + x, mouthY + 2, mouthX + x + 3, mouthY + 6, SH110X_WHITE); display.drawLine(mouthX + x + 3, mouthY + 6, mouthX + x + 6, mouthY + 2, SH110X_WHITE); } break;
    case 15: display.fillRoundRect(mouthX - 10, mouthY, 20, 3, 1, SH110X_WHITE); break;
    default: display.fillRoundRect(mouthX - 10, mouthY + 3, 20, 3, 1, SH110X_WHITE); break;
  }
  if (mood == 9 || mood == 5) {
    for (int i = 0; i < 3; ++i) { display.drawLine(15 + i * 4 + dx, 37 + dy, 17 + i * 4 + dx, 33 + dy, SH110X_WHITE); display.drawLine(103 + i * 4 + dx, 37 + dy, 105 + i * 4 + dx, 33 + dy, SH110X_WHITE); }
  }
  if (mood == 11) {
    int y = 37 + dy + (int)(motion * 8) % 7;
    display.fillCircle(28 + dx, y, 3, SH110X_WHITE); display.fillCircle(100 + dx, y, 3, SH110X_WHITE);
  }
  if (mood == 12) {
    display.drawLine(28 + dx, 8 + dy, 47 + dx, 5 + dy, SH110X_WHITE);
    display.drawLine(80 + dx, 5 + dy, 99 + dx, 8 + dy, SH110X_WHITE);
    display.fillTriangle(114, 20, 111, 27, 117, 27, SH110X_WHITE);
    display.fillCircle(114, 28, 3, SH110X_WHITE);
  }
  if (mood == 10) {
    display.drawRoundRect(22 + dx, 12 + dy, 32, 22, 4, SH110X_WHITE);
    display.drawRoundRect(74 + dx, 12 + dy, 32, 22, 4, SH110X_WHITE);
    display.drawLine(54 + dx, 19 + dy, 74 + dx, 19 + dy, SH110X_WHITE);
    faceCurve(mouthX, mouthY, 26, 6, true);
  }
  if (mood == 14) {
    int x = 14, y = 10 + roundf(beat * 2);
    display.drawLine(x - 4, y, x + 4, y, SH110X_WHITE); display.drawLine(x, y - 4, x, y + 4, SH110X_WHITE);
    display.drawLine(110, 40, 118, 40, SH110X_WHITE); display.drawLine(114, 36, 114, 44, SH110X_WHITE);
  }
  if (mood == 2) {
    int drift = (int)(motion * 4) % 8;
    display.setTextSize(1); display.setTextColor(SH110X_WHITE); display.setCursor(107 + drift, 12 - drift); display.print('Z');
  }
  if (present) display.display();
}

void drawMotionGreeting(int mood, float motion) {
  drawRobotFace(mood, motion, false, false);
  // A rising exclamation, orbiting sparkles, and a small waving hand.
  if (mood == 7) {
    int y = 9 - roundf(fabsf(sinf(motion * 5)) * 4);
    display.fillRoundRect(62, y, 3, 7, 1, SH110X_WHITE);
    display.fillCircle(63, y + 10, 1, SH110X_WHITE);
  } else if (mood == 14) {
    int x = 64 + roundf(sinf(motion * 4) * 12);
    int y = 7 + roundf(cosf(motion * 4) * 3);
    display.drawLine(x - 3, y, x + 3, y, SH110X_WHITE);
    display.drawLine(x, y - 3, x, y + 3, SH110X_WHITE);
  } else {
    int x = 115 + roundf(sinf(motion * 10) * 3);
    display.drawLine(111, 51, x, 41, SH110X_WHITE);
    display.drawLine(x, 41, x - 3, 36, SH110X_WHITE);
    display.drawLine(x, 41, x + 1, 35, SH110X_WHITE);
    display.drawLine(x, 41, x + 4, 37, SH110X_WHITE);
  }
  display.display();
}
