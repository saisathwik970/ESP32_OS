🚀 ESP32 Mobile OS

A Smartphone-Inspired Operating Environment Built on ESP32

ESP32 Mobile OS is a lightweight, browser-based operating environment developed using the ESP32 microcontroller. It transforms an ESP32 Dev Module into a smartphone-inspired embedded platform with an interactive interface accessible through a smartphone, tablet, or computer browser.

The project integrates embedded C/C++ programming, Wi-Fi communication, web technologies, hardware control, and onboard file management into a unified system.

Instead of requiring a dedicated display, the ESP32 hosts its own web interface, allowing users to interact with and manage the device wirelessly.

---

📱 Project Preview

ESP32 Mobile OS – Main Interface

A smartphone-inspired interface featuring a lock screen, application launcher, system monitor, and integrated utilities.

Access: Smartphone / Tablet / Desktop Browser.

---

✨ Key Features

The system includes 10 integrated applications:

Application| Description
📊 System Monitor| Monitors heap memory, Wi-Fi signal strength, chip temperature, and system information.
🔌 GPIO Controller| Controls GPIO pins through digital input/output and PWM functionality.
💻 Terminal| Executes embedded device commands and system operations.
📁 File Manager| Creates, reads, edits, and deletes files using LittleFS.
📝 Notes| Browser-based notepad with automatic saving.
🔦 Torch| Controls onboard LED with adjustable PWM brightness.
🕒 Clock| Provides time synchronization using NTP.
🧮 Calculator| Integrated mathematical utility.
🔄 OTA Update| Supports wireless firmware updates through the browser.
⚙️ Settings| Manages Wi-Fi, network scanning, authentication PIN, and device operations.

---

🛠️ Technology Stack

Component| Technology
Microcontroller| ESP32 Dev Module
Programming Language| Embedded C/C++
Development Framework| Arduino Framework
Wireless Communication| Wi-Fi
Web Server| HTTP
Frontend| HTML, CSS, JavaScript
File System| LittleFS
API Communication| REST-style HTTP APIs
Firmware Updates| OTA
Time Synchronization| NTP

---

🏗️ System Architecture

       Smartphone / Computer
                |
           Web Browser
                |
             Wi-Fi
                |
        ESP32 Web Server
                |
         HTTP API Layer
                |
        ESP32 Firmware
                |
       ------------------
       |        |       |
      GPIO    LittleFS  Wi-Fi
       |        |       |
       ------------------
                |
         ESP32 Hardware

Architecture Overview

1. Hardware Layer: ESP32 microcontroller, GPIO peripherals, and onboard flash.
2. Firmware Layer: Embedded C/C++ handles hardware operations and system management.
3. Networking Layer: Wi-Fi and HTTP communication connect the ESP32 with clients.
4. Application Layer: Provides integrated utilities and device-management functions.
5. User Interface Layer: HTML, CSS, and JavaScript provide browser-based interaction.

---

⚙️ Hardware Requirements

- ESP32 Dev Module.
- USB data cable.
- Computer with Arduino IDE.
- Smartphone or computer with Wi-Fi connectivity.

💻 Software Requirements

- Arduino IDE.
- ESP32 Board Package by Espressif Systems.
- Compatible ESP32 development environment.

---

🚀 Installation and Setup

Step 1: Install Arduino IDE

Download and install Arduino IDE.

Step 2: Install ESP32 Board Package

Open Arduino IDE → Boards Manager.

Search for:

"esp32 by Espressif Systems"

Install the ESP32 board package.

Step 3: Open Project

Open the following sketch:

"ESP32_MobileOS.ino"

Ensure that "index_html.h" is present in the same sketch directory.

Step 4: Configure Board

Select:

- Board: ESP32 Dev Module
- Port: Your ESP32 COM port
- Partition Scheme: Compatible partition with sufficient application space and OTA support.

Step 5: Upload Firmware

Connect the ESP32 through USB and upload the firmware.

---

📡 First-Time Connection

After uploading the firmware:

1. Power on the ESP32.
2. Open Wi-Fi settings on your smartphone.
3. Connect to the ESP32 access point.

Default Wi-Fi Credentials:

- SSID: "ESP32-OS"
- Password: "esp32os123"

4. Open your browser.
5. Navigate to:

"http://192.168.4.1"

6. Enter the initial PIN:

"1234"

7. Open Settings and configure your Wi-Fi network.
8. Change the default authentication PIN.

After connecting to your local network, access the device using its assigned IP address or "http://esp32os.local" where supported.

---

🔐 Security Features

The project incorporates several basic security mechanisms:

- PIN-based authentication.
- Session-token-based API authentication.
- Temporary login lockout after repeated incorrect PIN attempts.
- Session invalidation after PIN changes.
- Protection against modifying selected critical GPIO pins.

Security Note: The web interface uses HTTP. Do not expose the ESP32 web server directly to the public internet. Change default credentials before deployment.

---

🔧 Project Development Highlights

This project explores several important embedded engineering concepts:

- Embedded firmware development.
- Hardware and software integration.
- Wireless device management.
- GPIO and PWM control.
- Embedded filesystem management.
- HTTP-based device communication.
- Memory and system monitoring.
- OTA firmware management.
- Browser-based embedded interfaces.

---

🔮 Future Scope

Potential improvements include:

- Integration of additional sensors and actuators.
- Advanced hardware monitoring.
- Expanded terminal functionality.
- Additional embedded applications.
- Improved security and authentication.
- More advanced device-management capabilities.

---

🎯 Project Objective

The primary objective is to explore how a resource-constrained microcontroller can provide a smartphone-inspired interactive environment by combining embedded programming, wireless communication, web technologies, and hardware control.

This project demonstrates the possibilities of developing flexible and accessible embedded interfaces using affordable microcontroller platforms.

---

👨‍💻 Developer

Sai Sathwik Mavuduru

GitHub: "@saisathwik970" (https://github.com/saisathwik970)

Project Repository: "ESP32_OS" (https://github.com/saisathwik970/ESP32_OS)

---

📜 License

This project is licensed under the MIT License. See the LICENSE file for details.

---

⭐ If you find this project interesting, consider giving the repository a star!

Always Curious. Always Building. Always Learning.
