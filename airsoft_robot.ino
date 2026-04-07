#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <ArduinoOTA.h>
#include <ESP32Servo.h>

// WiFi Credentials
const char* ssid = "C3_Robot_Lab";
const char* password = "password123";

bool fullAuto = true;           // True = Full, False = Semi
bool semiTriggered = false;     // Tracks if we are currently in a semi-auto pulse
unsigned long fireStartTime = 0; // Records when the LED turned on
bool semiLock = false;          // Prevents re-triggering in semi-auto

AsyncWebServer server(80);

// Servo Setup
Servo pistolTilt;
int servoAngle = 90;
bool servoUpActive = false;   
bool servoDownActive = false; 
unsigned long lastServoMove = 0;
const int servoSpeed = 15;    

// Motor Pins
const int allPins[] = {0, 1, 3, 4, 5, 6, 18, 7}; 

// LED/Firing Setup
const int firePin = 10;

void stopAll() {
  for(int i = 0; i < 8; i++) {
    digitalWrite(allPins[i], LOW);
  }
}

void setup() {
  Serial.begin(115200);

  for(int i = 0; i < 8; i++) {
    pinMode(allPins[i], OUTPUT);
    digitalWrite(allPins[i], LOW);
  }

  pinMode(firePin, OUTPUT);

  // Attach Servo to Pin 19
  pistolTilt.setPeriodHertz(50); 
  pistolTilt.attach(19, 500, 2400); 
  pistolTilt.write(servoAngle);

  WiFi.softAP(ssid, password);
  Serial.println("AP IP: " + WiFi.softAPIP().toString());

  // OTA Setup
  ArduinoOTA.setHostname("C3-Robot-Main");
  ArduinoOTA.setPassword("admin");
  ArduinoOTA.onStart([]() { stopAll(); });
  ArduinoOTA.begin();

  // Webpage
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">
    <style>
        body { font-family: sans-serif; display: flex; flex-direction: column; align-items: center; justify-content: center; height: 100vh; margin: 0; background: #121212; color: #fff; }
        .container { display: flex; flex-direction: column; align-items: center; justify-content: center; }
        .grid { display: grid; grid-template-columns: repeat(3, 90px); grid-gap: 20px; }
        .btn { width: 90px; height: 90px; background: #333; border: 2px solid #555; color: white; border-radius: 15px; font-size: 30px; touch-action: none; display: flex; align-items: center; justify-content: center; }
        .btn:active { background: #ff5722; box-shadow: 0 0 20px #ff5722; }
        .u { grid-column: 1; grid-row: 1; font-size: 20px; }
        .l { grid-column: 1; grid-row: 2; }
        .f { grid-column: 2; grid-row: 1; }
        .fire { grid-column: 2; grid-row: 2; font-size: 20px; background: #222; border: 2px solid #fff; }
        .b { grid-column: 2; grid-row: 3; }
        .d { grid-column: 3; grid-row: 1; font-size: 20px; }
        .r { grid-column: 3; grid-row: 2; }
        .switch-container { display: flex; align-items: center; gap: 15px; margin-bottom: 30px; }
        .mode-label { font-size: 14px; font-weight: bold; color: #888; }
        .active-label { color: #fff; }
        .switch { position: relative; display: inline-block; width: 80px; height: 34px; }
        .switch input { opacity: 0; width: 0; height: 0; }
        .slider { position: absolute; cursor: pointer; top: 0; left: 0; right: 0; bottom: 0; background-color: #333; border: 2px solid #555; transition: .4s; border-radius: 34px; }
        .slider:before { position: absolute; content: ""; height: 24px; width: 24px; left: 4px; bottom: 3px; background-color: #fff; transition: .4s; border-radius: 50%; }
        input:checked + .slider { background-color: #555; }
        input:checked + .slider:before { transform: translateX(44px); }
        .slider:after { content: 'SEMI'; color: white; display: block; position: absolute; transform: translate(-50%,-50%); top: 50%; left: 65%; font-size: 10px; font-family: Verdana, sans-serif; }
        input:checked + .slider:after { content: 'FULL'; left: 35%; }
    </style>
</head>
<body>
    <div class="container">
        <div class="switch-container">
            <span id="semi-txt" class="mode-label active-label">SEMI</span>
            <label class="switch">
                <input type="checkbox" id="modeCheck" onchange="toggleMode(this.checked)">
                <span class="slider"></span>
            </label>
            <span id="full-txt" class="mode-label">FULL</span>
        </div>
        <h2>ROBOT CONTROL</h2>
        <div class="grid">
            <button class="btn f" onmousedown="s('f')" onmouseup="s('s')" ontouchstart="s('f')" ontouchend="s('s')">▲</button>
            <button class="btn l" onmousedown="s('l')" onmouseup="s('s')" ontouchstart="s('l')" ontouchend="s('s')">◀</button>
            <button class="btn r" onmousedown="s('r')" onmouseup="s('s')" ontouchstart="s('r')" ontouchend="s('s')">▶</button>
            <button class="btn b" onmousedown="s('b')" onmouseup="s('s')" ontouchstart="s('b')" ontouchend="s('s')">▼</button>
            <button class="btn u" onmousedown="s('u')" onmouseup="s('s')" ontouchstart="s('u')" ontouchend="s('s')">Up</button>
            <button class="btn d" onmousedown="s('d')" onmouseup="s('s')" ontouchstart="s('d')" ontouchend="s('s')">Down</button>
            <button class="btn fire" onmousedown="s('x')" onmouseup="s('s')" ontouchstart="s('x')" ontouchend="s('s')">💥</button>
        </div>
    </div>
    <script>
        function s(dir) { fetch(`/m?d=${dir}`); }
        function toggleMode(isFull) {
            const semiTxt = document.getElementById('semi-txt');
            const fullTxt = document.getElementById('full-txt');
            if(isFull) {
                fetch(`/mode?m=full`);
                fullTxt.classList.add('active-label');
                semiTxt.classList.remove('active-label');
            } else {
                fetch(`/mode?m=semi`);
                semiTxt.classList.add('active-label');
                fullTxt.classList.remove('active-label');
            }
        }
    </script>
</body>
</html>)rawliteral";
    request->send(200, "text/html", html);
  });

  // --- ADDED THIS ROUTE ---
  server.on("/mode", HTTP_GET, [](AsyncWebServerRequest *request){
    if (request->hasParam("m")) {
      String m = request->getParam("m")->value();
      fullAuto = (m == "full");
      Serial.println(fullAuto ? "Mode: FULL-AUTO" : "Mode: SEMI-AUTO");
    }
    request->send(200, "text/plain", "OK");
  });

  // Request Handler for Movement and Firing
  server.on("/m", HTTP_GET, [](AsyncWebServerRequest *request){
    if (request->hasParam("d")) {
      String d = request->getParam("d")->value();
      
      if (d == "s") {
        stopAll();
        servoUpActive = false;
        servoDownActive = false;
        semiLock = false; // Reset lock when button is released
        if (fullAuto) digitalWrite(firePin, LOW);
      } 
      else if (d == "f") {
        stopAll();
        digitalWrite(0, HIGH); digitalWrite(18, HIGH); 
        digitalWrite(5, HIGH); digitalWrite(6, HIGH);
      } 
      else if (d == "b") {
        stopAll();
        digitalWrite(1, HIGH); digitalWrite(3, HIGH); 
        digitalWrite(4, HIGH); digitalWrite(7, HIGH);
      } 
      else if (d == "l") { 
        stopAll();
        digitalWrite(1, HIGH); digitalWrite(18, HIGH); 
        digitalWrite(4, HIGH); digitalWrite(6, HIGH); 
      } 
      else if (d == "r") { 
        stopAll();
        digitalWrite(0, HIGH); digitalWrite(3, HIGH); 
        digitalWrite(5, HIGH); digitalWrite(7, HIGH); 
      }
      else if (d == "u") { 
        servoUpActive = false;
        servoDownActive = true;
      }
      else if (d == "d") { 
        servoUpActive = true;
        servoDownActive = false;
      }
      else if (d == "x") { 
        if (fullAuto) {
          digitalWrite(firePin, HIGH);
        } else {
          // Semi-Auto: Fire once and lock until release ('s')
          if (!semiTriggered && !semiLock) { 
            digitalWrite(firePin, HIGH);
            fireStartTime = millis();
            semiTriggered = true;
            semiLock = true; 
          }
        }
      }
    }
    request->send(200, "text/plain", "OK");
  });

  server.begin();
}

void loop() {
  ArduinoOTA.handle();

  if (millis() - lastServoMove > servoSpeed) {
    if (servoUpActive && servoAngle < 180) {
      servoAngle++;
      pistolTilt.write(servoAngle);
    }
    if (servoDownActive && servoAngle > 0) {
      servoAngle--;
      pistolTilt.write(servoAngle);
    }
    lastServoMove = millis();
  }

  // Semi-auto burst timer logic
  if (semiTriggered) {
    if (millis() - fireStartTime >= 165) { 
      digitalWrite(firePin, LOW);
      semiTriggered = false; 
    }
  }
}