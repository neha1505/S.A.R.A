<b>S.A.R.A. (Search And Rescue Assistant) Robot</b>

<b>S.A.R.A.</b> is an <b>ESP32</b>-powered mobile robot developed for robotic exploration, environment monitoring, and hazard detection. Equipped with a suite of sensors, <b>S.A.R.A.</b> monitors ambient conditions (<b>gas levels</b>, <b>temperature</b>, <b>motion</b>, and <b>obstacle distance</b>) and is remotely controllable via an interactive, web-based command dashboard hosted directly on the <b>ESP32</b> microcontroller.

---

<b>Key Features</b>

- <b>Web Dashboard</b>: An interactive web interface featuring real-time telemetry updates.
- <b>Locomotion Controls</b>: Remote drive overrides mapped to HTTP routes (`/forward`, `/back`, `/left`, `/right`, `/stop`). Supports both web interface buttons and keyboard bindings (Arrow keys or `W`/`A`/`S`/`D`).
- <b>Hazard & Gas Detection</b>: Continuous monitoring of ambient gas levels with an automatic safety alarm system (active buzzer triggers when gas levels exceed `3500`, setting status to `DANGER`).
- <b>Obstacle Collision Avoidance</b>: Clearance checking via an <b>HC-SR04</b> ultrasonic sensor to alert operators of obstacles.
- <b>Human Motion Tracking</b>: <b>PIR</b> sensor to detect movement in the surroundings, signaling locally via an onboard <b>LED</b>.
- <b>Ambient Thermal Metrics</b>: Real-time ambient temperature tracking via a <b>DHT11</b> sensor.
- <b>Camera Stream Integration</b>: Integrates a video feed and auxiliary <b>LED</b> illumination control from a paired <b>ESP32-CAM</b> module.

---

<b>Hardware Components</b>

1. <b>Microcontroller</b>: <b>ESP32 Development Board</b>
2. <b>Motor Driver</b>: <b>L298N Dual H-Bridge Motor Driver</b>
3. <b>Chassis & Propulsion</b>: 4WD/2WD Chassis with DC Geared Motors
4. <b>Sensors</b>:
   - <b>DHT11</b>: Temperature & Humidity Sensor
   - <b>HC-SR04</b>: Ultrasonic Distance Sensor
   - <b>MQ Gas Sensor</b>: Analog Gas Sensor (e.g., MQ-2 / MQ-135)
   - <b>PIR Sensor</b>: Motion Sensor
5. <b>Actuators & Indicators</b>:
   - <b>Active Buzzer</b> (hazard alert)
   - <b>LED</b> (motion detection warning)
6. <b>Camera Subsystem</b>: <b>ESP32-CAM</b> (independent stream source)
7. <b>Power Source</b>: Li-ion rechargeable batteries (e.g., 18650 cells) for independent mobile operation.

---

<b>Pin Configurations</b>

The <b>ESP32</b> pins are configured in the <b>S.A.R.A_Robot.ino</b> source file as follows:

| Component | ESP32 GPIO Pin | Type | Function |
| :--- | :---: | :---: | :--- |
| <b>PIR Sensor</b> | GPIO 4 | Input (Pull-down) | Motion Detection |
| <b>HC-SR04 (Trig)</b> | GPIO 5 | Output | Ultrasonic Trigger |
| <b>HC-SR04 (Echo)</b> | GPIO 18 | Input | Ultrasonic Echo |
| <b>Gas Sensor (Analog)</b> | GPIO 34 | Input (Analog) | Gas / Smoke Detection |
| <b>Buzzer</b> | GPIO 13 | Output | Safety Alert Buzzer |
| <b>LED</b> | GPIO 12 | Output | Motion Alert LED |
| <b>DHT11 Data Pin</b> | GPIO 15 | Input / Output | Temperature Readings |
| <b>L298N IN1</b> | GPIO 14 | Output | Left Motors (Forward) |
| <b>L298N IN2</b> | GPIO 27 | Output | Left Motors (Reverse) |
| <b>L298N IN3</b> | GPIO 26 | Output | Right Motors (Forward) |
| <b>L298N IN4</b> | GPIO 25 | Output | Right Motors (Reverse) |

---

<b>Software & Libraries</b>

The firmware is built using <b>C++ / Arduino IDE</b>. Ensure the following libraries are installed in your <b>Arduino IDE</b> environment before compilation:

- <b>WiFi</b> (built-in ESP32 core library)
- <b>WebServer</b> (built-in ESP32 core library)
- <b>DHT Sensor Library</b> by Adafruit (requires the <b>Adafruit Unified Sensor</b> library dependency)

---

<b>Setup & Installation</b>

1. <b>Clone the Repository</b>:
   ```bash
   git clone https://github.com/<your-username>/S.A.R.A_Robot.git
   cd S.A.R.A_Robot
   ```

2. <b>Configure WiFi Credentials</b>:
   Open the <b>S.A.R.A_Robot.ino</b> file and update the credentials in the WiFi section:
   ```cpp
   const char* ssid = "YOUR_WIFI_SSID";
   const char* password = "YOUR_WIFI_PASSWORD";
   ```

3. <b>Configure ESP32-CAM Address (Optional)</b>:
   If using an <b>ESP32-CAM</b> module, update its IP address in the HTML dashboard section of <b>S.A.R.A_Robot.ino</b> to match your camera module's network address:
   ```html
   <img class="cam-feed" src="http://<ESP32_CAM_IP>:81/stream" ...>
   ...
   <button class="t-btn" onpointerdown="fetch('http://<ESP32_CAM_IP>:82/ledon')">LED [ON]</button>
   <button class="t-btn" onpointerdown="fetch('http://<ESP32_CAM_IP>:82/ledoff')">LED [OFF]</button>
   ```

4. <b>Upload the Code</b>:
   - Open <b>S.A.R.A_Robot.ino</b> in <b>Arduino IDE</b>.
   - Go to <b>Tools > Board</b> and select your ESP32 board (e.g., <b>ESP32 Dev Module</b>).
   - Select the correct <b>COM port</b>.
   - Click <b>Upload</b>.

5. <b>Access the Rover Dashboard</b>:
   - Open the <b>Arduino Serial Monitor</b> at <b>115200 baud</b>.
   - Note the <b>IP address</b> printed on successful WiFi connection (e.g., `192.168.x.x`).
   - Enter the <b>IP address</b> in a web browser on any device connected to the same local network.
   - Control <b>S.A.R.A.</b> using the on-screen buttons or your keyboard (`W`/`A`/`S`/`D` or arrow keys).

---

<b>Authors</b>

This project was developed by:
- <b>Neha Susan Biju</b>
- <b>Neha Fathima S</b>
- <b>Vani A. K</b>
- <b>Gayathri.S</b>
