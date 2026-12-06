# 🤖 RoboEye-C3

An interactive mini desktop robot powered by an ESP32-C3 and a 128×64 OLED display, featuring smooth animated eyes, customizable facial expressions, wireless controls and custom image uploads.

This project combines embedded systems, IoT, electronics and web development to create an interactive desktop companion.

## ✨ Current Features

- Smooth animated eye movements
- Automatic and manual blinking
- Built-in Wi-Fi hotspot
- Mobile-friendly web controller
- Six selectable facial expressions
- Adjustable animation speed (0.25×–3×)
- Pause and resume animations
- Custom photo uploads
- Real-time monochrome photo preview
- Image threshold adjustment
- Image color inversion
- Offline operation without internet access

## 🎭 Facial Expressions

| Expression | Description |
|---|---|
| Neutral | Default robot eyes |
| Happy | Cheerful eyes |
| Sleepy | Tired eyes |
| Angry | Angry expression |
| Curious | Asymmetrical eyes |
| Love | Heart-shaped eyes |

## 🆕 Latest Update — v1.1

**Wi-Fi, Face Control & Custom Image Update**

The ESP32-C3 now hosts its own web controller, allowing users to interact with the robot directly from a smartphone or computer without an internet connection.

Users can change facial expressions, adjust animation speed, trigger blinking and upload custom images to the OLED display.

## 🛠️ Hardware Components

| Component | Specification |
|---|---|
| Microcontroller | ESP32-C3 Super Mini |
| Display | 128×64 SH1106 OLED |
| Communication | I2C |
| Power | USB-C |
| Prototype | Breadboard and jumper wires |

## 🔌 Wiring Configuration

| OLED | ESP32-C3 |
|---|---|
| VCC | 3.3V |
| GND | GND |
| SDA | GPIO 6 |
| SCL | GPIO 7 |

I2C address: `0x3C`

## 💻 Technologies Used

- Arduino IDE
- C/C++
- HTML5
- CSS3
- JavaScript
- ESP32 Wi-Fi
- HTTP API
- HTML Canvas
- Adafruit GFX Library
- Adafruit SH110X Library

## 📂 Project Structure

| File | Description |
|---|---|
| `RoboEye.ino` | Main firmware and animation logic |
| `controller.h` | Embedded web controller interface |
| `SETUP.txt` | Installation and configuration guide |
| `README.md` | Project documentation |

## 🚀 Getting Started

1. Clone or download this repository.
2. Keep `RoboEye.ino` and `controller.h` in the same RoboEye folder.
3. Open `RoboEye.ino` in Arduino IDE.
4. Install Adafruit GFX and Adafruit SH110X libraries.
5. Select **ESP32C3 Dev Module**.
6. Connect the ESP32-C3 and select the correct USB port.
7. Upload the firmware.

## 📶 Wi-Fi Controller

1. Connect your phone or computer to the ESP32's configured Wi-Fi hotspot.
2. Open your browser.
3. Navigate to `http://192.168.4.1`.
4. Start controlling RoboEye-C3.

No internet connection is required.

The hotspot name and password can be configured in `RoboEye.ino`.

## 🖼️ Custom Image Upload

The web controller supports PNG, JPEG and WebP images up to 10 MB.

Images are converted into a 128×64 monochrome bitmap directly in the browser before being transmitted to the ESP32.

Users can adjust the image threshold, invert colors, preview the result and save the converted image as a PNG.

Uploaded images are temporarily stored in RAM and cleared when the ESP32 restarts.

## 🔗 API Endpoints

| Method | Endpoint | Function |
|---|---|---|
| GET | `/` | Web controller |
| GET | `/api/state` | Retrieve robot status |
| POST | `/api/control` | Update animation and expression settings |
| POST | `/api/photo` | Upload monochrome bitmap |

## 📊 Firmware Compilation

| Resource | Usage |
|---|---|
| Flash memory | 81% |
| Static RAM | 12% |
| ESP32 Core | 3.3.12 |

Firmware compilation completed successfully. Physical hardware validation is ongoing.

## 📋 Development Roadmap

### Software

- [x] OLED integration
- [x] Animated robot eyes
- [x] Smooth eye movements
- [x] Wi-Fi integration
- [x] Web-based control dashboard
- [x] Multiple facial expressions
- [x] Adjustable animation speed
- [x] Custom image upload

### Future Hardware

- [ ] Touch sensor interaction
- [ ] Rechargeable battery
- [ ] Battery level indicator
- [ ] Physical on/off switch
- [ ] 3D-designed casing
- [ ] Portable standalone operation

## 📜 Version History

| Version | Update |
|---|---|
| v1.0 | Initial smooth robot eye animations |
| v1.1 | Wi-Fi controller, facial expressions, speed control and custom image uploads |

## 🎯 Project Goal

To develop an affordable, portable and interactive desktop companion using embedded programming, wireless communication, electronics and 3D design.

## 📌 Project Status

🟢 Actively under development.

---

Built with curiosity, creativity and a passion for technology. 🤖