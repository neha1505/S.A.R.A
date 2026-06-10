#include <WiFi.h>
#include <WebServer.h>
#include "DHT.h"

// -------- WIFI --------
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

WebServer server(80);

// -------- Sensor Pins --------
#define PIR 4
#define TRIG 5
#define ECHO 18
#define GAS 34
#define BUZZER 13
#define LED 12

// -------- Motor Driver (L298N) --------
#define IN1 14
#define IN2 27
#define IN3 26
#define IN4 25

// -------- Temperature Sensor --------
#define DHTPIN 15
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

long duration;
int distance;
int gasValue;
int motion;
float temperature;

String statusState = "SAFE";


// -------- ROBOT MOVEMENT --------

void forward(){
digitalWrite(IN1,LOW);
digitalWrite(IN2,HIGH);
digitalWrite(IN3,LOW);
digitalWrite(IN4,HIGH);
}

void backward(){
digitalWrite(IN1,HIGH);
digitalWrite(IN2,LOW);
digitalWrite(IN3,HIGH);
digitalWrite(IN4,LOW);
}

void left(){
digitalWrite(IN1,LOW);
digitalWrite(IN2,HIGH);
digitalWrite(IN3,HIGH);
digitalWrite(IN4,LOW);
}

void right(){
digitalWrite(IN1,HIGH);
digitalWrite(IN2,LOW);
digitalWrite(IN3,LOW);
digitalWrite(IN4,HIGH);
}

void stopRobot(){
digitalWrite(IN1,LOW);
digitalWrite(IN2,LOW);
digitalWrite(IN3,LOW);
digitalWrite(IN4,LOW);
}


// -------- SETUP --------

void setup(){

Serial.begin(115200);

pinMode(PIR, INPUT_PULLDOWN);
pinMode(TRIG, OUTPUT);
pinMode(ECHO, INPUT);
pinMode(BUZZER, OUTPUT);
pinMode(LED, OUTPUT);

pinMode(IN1, OUTPUT);
pinMode(IN2, OUTPUT);
pinMode(IN3, OUTPUT);
pinMode(IN4, OUTPUT);

dht.begin();

Serial.println("Warming up PIR sensor...");
delay(30000);

// WIFI connection
WiFi.begin(ssid,password);

Serial.print("Connecting to WiFi");

while(WiFi.status()!=WL_CONNECTED){
delay(500);
Serial.print(".");
}

Serial.println();
Serial.println("WiFi Connected!");
Serial.print("IP Address: ");
Serial.println(WiFi.localIP());

// -------- SERVER ROUTES --------

server.on("/",dashboard);

server.on("/forward",[](){
forward();
server.send(200,"text/plain","OK");
});

server.on("/back",[](){
backward();
server.send(200,"text/plain","OK");
});

server.on("/left",[](){
left();
server.send(200,"text/plain","OK");
});

server.on("/right",[](){
right();
server.send(200,"text/plain","OK");
});

server.on("/stop",[](){
stopRobot();
server.send(200,"text/plain","OK");
});

server.on("/data", [](){
  String csv = String(distance) + "," + String(gasValue) + "," + String(temperature) + "," + String(motion);
  server.send(200, "text/plain", csv);
});

server.begin();
}


// -------- MAIN LOOP --------

void loop(){

server.handleClient();

// Ultrasonic
digitalWrite(TRIG,LOW);
delayMicroseconds(2);

digitalWrite(TRIG,HIGH);
delayMicroseconds(10);
digitalWrite(TRIG,LOW);

duration = pulseIn(ECHO,HIGH,30000);
distance = duration * 0.034 / 2;

// Gas Sensor
gasValue = analogRead(GAS);

// PIR
motion = digitalRead(PIR);

// Temperature
temperature = dht.readTemperature();


// -------- PIR LED --------
if(motion == HIGH)
digitalWrite(LED,HIGH);
else
digitalWrite(LED,LOW);


// -------- ALERT SYSTEM --------

if(gasValue > 3500)
{
digitalWrite(BUZZER,HIGH);
statusState = "DANGER";
}
else
{
digitalWrite(BUZZER,LOW);
statusState = "SAFE";
}

delay(200);

}


// -------- DASHBOARD --------

void dashboard(){

String html = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">
  <title>Rover Command</title>
  <style>
    @import url('https://fonts.googleapis.com/css2?family=Share+Tech+Mono&display=swap');
    :root { --bg: #050505; --panel: #111111; --text: #e0e0e0; --highlight: #ff5500; --safe: #00ff66; --warn: #ffbb00; --danger: #ff0033; }
    body {
      margin: 0; padding: 10px; background: var(--bg); color: var(--text);
      font-family: 'Share Tech Mono', 'Courier New', monospace;
      user-select: none; -webkit-user-select: none; -webkit-touch-callout: none;
    }
    .header { border-bottom: 2px solid var(--highlight); padding-bottom: 10px; margin-bottom: 20px; display: flex; justify-content: space-between; align-items: center;}
    .header h1 { margin: 0; font-size: 1.4rem; color: var(--highlight); text-transform: uppercase; letter-spacing: 2px; }
    .status-badge { padding: 4px 10px; border: 1px solid var(--safe); color: var(--safe); font-weight: bold; background: rgba(0,255,102,0.1); }
    
    .grid { display: grid; gap: 15px; grid-template-columns: 1fr; }
    @media(min-width: 800px) { .grid { grid-template-columns: 1.2fr 1fr; } }
    
    .panel { background: var(--panel); border: 1px solid #333; position: relative; padding: 15px; }
    .panel::before { content: ''; position: absolute; top: 0; left: 0; width: 10px; height: 10px; border-top: 2px solid var(--highlight); border-left: 2px solid var(--highlight); }
    .panel::after { content: ''; position: absolute; bottom: 0; right: 0; width: 10px; height: 10px; border-bottom: 2px solid var(--highlight); border-right: 2px solid var(--highlight); }
    
    .panel-title { font-size: 0.85rem; color: #777; margin-top: 0; margin-bottom: 10px; text-transform: uppercase; letter-spacing: 1px; }
    
    .cam-feed { width: 100%; border: 1px solid #444; display: block; filter: contrast(1.1); margin-bottom: 15px; }
    
    .data-grid { display: grid; grid-template-columns: 1fr 1fr; gap: 10px; }
    .data-box { background: #0a0a0a; padding: 10px; border: 1px solid #222; border-left: 3px solid #444; display: flex; flex-direction: column; justify-content: space-between; min-height: 80px;}
    .d-label { font-size: 0.7rem; color: #888; }
    .d-val { font-size: 1.4rem; color: var(--text); margin: 5px 0; }
    .d-status { font-size: 0.7rem; font-weight: bold; padding: 2px 5px; display: inline-block; align-self: flex-start;}
    
    .ctrl-grid { display: grid; grid-template-columns: 1fr 1fr 1fr; gap: 8px; justify-content: center; margin: 15px 0; max-width: 250px; margin-left: auto; margin-right: auto;}
    .c-btn { 
      background: #1a1a1a; color: var(--highlight); border: 1px solid var(--highlight); 
      height: 60px; font-size: 20px; font-family: monospace; display: flex; align-items: center; justify-content: center;
      cursor: pointer; touch-action: manipulation; transition: 0.1s;
    }
    .c-btn:active { background: var(--highlight); color: #000; }
    #up { grid-column: 2; } #left { grid-column: 1; } #down { grid-column: 2; } #right { grid-column: 3; }
    
    .tool-bar { display: flex; gap: 10px; margin-top: 5px; }
    .t-btn { flex: 1; padding: 10px; background: #222; color: #ccc; border: 1px solid #444; font-family: inherit; cursor: pointer; text-transform: uppercase; transition: 0.2s;}
    .t-btn:active { background: var(--highlight); color: #000; }
    
    /* Dynamic classes */
    .st-ok { border-left-color: var(--safe); }
    .st-warn { border-left-color: var(--warn); }
    .st-crit { border-left-color: var(--danger); animation: flash 1s infinite alternate; }
    .txt-ok { color: var(--safe); }
    .txt-warn { color: var(--warn); }
    .txt-crit { color: var(--danger); }
    
    @keyframes flash { from { border-color: var(--danger); background: rgba(255,0,51,0.1); } to { border-color: #ff0033; background: #220000; } }
  </style>
</head>
<body onload="init()">
  <div class="header">
    <h1>[ COMMAND LINK ]</h1>
    <div id="sys-status" class="status-badge">ONLINE</div>
  </div>

  <div class="grid">
    
    <!-- LEFT COLUMN -->
    <div class="col">
      <div class="panel">
        <h2 class="panel-title">OPTICAL FEED</h2>
        <img class="cam-feed" src="http://10.133.243.198:81/stream" onerror="this.style.display='none'">
        
        <h2 class="panel-title">CAMERA AUX</h2>
        <div class="tool-bar">
          <button class="t-btn" onpointerdown="fetch('http://10.133.243.198:82/ledon')">LED [ON]</button>
          <button class="t-btn" onpointerdown="fetch('http://10.133.243.198:82/ledoff')">LED [OFF]</button>
        </div>
      </div>
    </div>

    <!-- RIGHT COLUMN -->
    <div class="col">
      
      <div class="panel" style="margin-bottom: 15px;">
        <h2 class="panel-title">TELEMETRY SENSORS</h2>
        <div class="data-grid">
          
          <div class="data-box" id="b-dist">
            <div class="d-label">SONAR RANGE</div>
            <div class="d-val"><span id="v-dist">0</span> cm</div>
            <div class="d-status" id="s-dist">WAIT...</div>
          </div>

          <div class="data-box" id="b-gas">
            <div class="d-label">ATMOSPHERE</div>
            <div class="d-val"><span id="v-gas">0</span> lvl</div>
            <div class="d-status" id="s-gas">WAIT...</div>
          </div>

          <div class="data-box" id="b-temp">
            <div class="d-label">THERMAL</div>
            <div class="d-val"><span id="v-temp">0</span> &deg;C</div>
            <div class="d-status" id="s-temp">WAIT...</div>
          </div>

          <div class="data-box" id="b-mot">
            <div class="d-label">INFRARED</div>
            <div class="d-val"><span id="v-mot">NO</span></div>
            <div class="d-status" id="s-mot">WAIT...</div>
          </div>

        </div>
      </div>

      <div class="panel">
        <h2 class="panel-title">DRIVE OVERRIDE</h2>
        <div class="ctrl-grid">
          <button id="up" class="c-btn" onpointerdown="fetch('/forward')" onpointerup="fetch('/stop')" onpointerout="fetch('/stop')">&#9650;</button>
          <button id="left" class="c-btn" onpointerdown="fetch('/left')" onpointerup="fetch('/stop')" onpointerout="fetch('/stop')">&#9664;</button>
          <button id="down" class="c-btn" onpointerdown="fetch('/back')" onpointerup="fetch('/stop')" onpointerout="fetch('/stop')">&#9660;</button>
          <button id="right" class="c-btn" onpointerdown="fetch('/right')" onpointerup="fetch('/stop')" onpointerout="fetch('/stop')">&#9654;</button>
        </div>
      </div>

    </div>

  </div>

  <script>
    function update(boxId, statId, val, stateStr, stateLvl) {
      let b = document.getElementById(boxId);
      let s = document.getElementById(statId);
      b.className = 'data-box ' + (stateLvl===0?'st-ok':(stateLvl===1?'st-warn':'st-crit'));
      s.className = 'd-status ' + (stateLvl===0?'txt-ok':(stateLvl===1?'txt-warn':'txt-crit'));
      s.innerText = stateStr;
    }
    function init(){
      setInterval(()=>{
        fetch('/data').then(r=>r.text()).then(d=>{
          let v=d.split(','); // dist, gas, temp, motion
          if(v.length>=4){
            
            let dist = parseFloat(v[0]);
            document.getElementById('v-dist').innerText = dist;
            update('b-dist','s-dist',dist, dist<10?'COLLISION':(dist<30?'PROXIMITY':'CLEAR'), dist<10?2:(dist<30?1:0));

            let gas = parseFloat(v[1]);
            document.getElementById('v-gas').innerText = gas;
            update('b-gas','s-gas',gas, gas>3500?'TOXIC':(gas>1000?'LEAK DETECTED':'OPTIMAL'), gas>3500?2:(gas>1000?1:0));

            let temp = parseFloat(v[2]);
            document.getElementById('v-temp').innerText = temp;
            update('b-temp','s-temp',temp, temp>40?'CRITICAL':(temp>30?'ELEVATED':'NORMAL'), temp>40?2:(temp>30?1:0));

            let mo = parseInt(v[3]);
            document.getElementById('v-mot').innerText = mo===1?'YES':'NO';
            update('b-mot','s-mot',mo, mo===1?'HUMAN DETECTED':'NEGATIVE', mo===1?1:0);

            let sys = document.getElementById('sys-status');
            if(gas>3500) { sys.innerText = "ALARM"; sys.style.color = 'var(--danger)'; sys.style.borderColor = 'var(--danger)'; sys.style.background = 'rgba(255,0,51,0.1)'; }
            else if(gas>1000 || mo===1) { sys.innerText = "CAUTION"; sys.style.color = 'var(--warn)'; sys.style.borderColor = 'var(--warn)'; sys.style.background = 'rgba(255,187,0,0.1)'; }
            else { sys.innerText = "ONLINE"; sys.style.color = 'var(--safe)'; sys.style.borderColor = 'var(--safe)'; sys.style.background = 'rgba(0,255,102,0.1)';}
          }
        }).catch(e=>{});
      }, 1000);
    }
    const keys = {ArrowUp:'/forward', ArrowDown:'/back', ArrowLeft:'/left', ArrowRight:'/right', w:'/forward', s:'/back', a:'/left', d:'/right', W:'/forward', S:'/back', A:'/left', D:'/right'};
    document.addEventListener('keydown', e=>{ if(!e.repeat && keys[e.key]) fetch(keys[e.key]); });
    document.addEventListener('keyup', e=>{ if(keys[e.key]) fetch('/stop'); });
    document.addEventListener('contextmenu', e=>e.preventDefault());
  </script>
</body>
</html>
)rawliteral";

server.send(200, "text/html", html);

}