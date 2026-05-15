// =======================
// STATE
// =======================
let state = {};
let selectedKeys = [];
let historyData = {};
let MAX_POINTS = 60; // adjustable via time period dropdown
const updateInterval = 50; // ms
const COLORS = ["#4fd1c5","#f0c674","#ff5c5c","#9aa0a6","#8b5cf6"];
let chart;
let graphUpdateEnabled = true;

// =======================
// CONSOLE
// =======================
let autoScrollEnabled = true;
const consoleToggle = document.getElementById("consoleToggle");
consoleToggle.addEventListener("click", () => {
    autoScrollEnabled = !autoScrollEnabled;
    consoleToggle.textContent = autoScrollEnabled ? "⏸️" : "▶️";
});

function log(msg, type="log"){
    const div = document.createElement("div");
    div.className = type;
    div.textContent = "> " + msg;
    switch(type){
        case "warn": div.style.color = "#ff9900"; break;
        case "error": div.style.color = "#ff4c4c"; break;
        default: div.style.color = "#ffffff"; break;
    }
    const consoleEl = document.getElementById("console");
    consoleEl.appendChild(div);
    if(autoScrollEnabled) consoleEl.scrollTop = consoleEl.scrollHeight;
}

// =======================
// TELEMETRY PANEL DYNAMIC ELEMENTS
// =======================
const telemetryPanel = document.getElementById("telemetryPanel");

function ensureTelemetryElement(key) {
    if (!document.getElementById(key.replace(/\./g,"_"))) {
        const el = document.createElement("div");
        el.className = "telemetry-item";
        el.dataset.key = key;
        el.id = key.replace(/\./g,"_");
        el.textContent = key + ": 0";
        el.addEventListener("click", () => {
            selectedKeys.includes(key) ? deselectKey(key) : selectKey(key);
        });
        telemetryPanel.appendChild(el);
    }
}

// Always include 'ping' as a telemetry item
ensureTelemetryElement("ping");

// =======================
// DASHBOARD UPDATE
// =======================
function onTelemetry(data){
    Object.assign(state, data);

    Object.keys(data).forEach(k => {
        ensureTelemetryElement(k);

        const el = document.getElementById(k.replace(/\./g,"_"));
        if(el) el.innerText = `${k}: ${(typeof data[k] === "number") ? data[k].toFixed(2) : data[k]}`;

        if(!historyData[k]){
            historyData[k] = Array(MAX_POINTS).fill(state[k] ?? 0);
        }

        historyData[k].push(state[k] ?? 0);
        if(historyData[k].length > MAX_POINTS){
            historyData[k].shift();
        }
    });

    selectedKeys.forEach(k => {
        while(historyData[k].length < MAX_POINTS){
            historyData[k].unshift(state[k] ?? 0);
        }
    });

    highlightTelemetry();
    renderPills();
}

// =======================
// CHART
// =======================
window.addEventListener("load",()=>{
    const ctx=document.getElementById("chart");
    chart=new Chart(ctx,{
        type:"line",
        data:{labels:[],datasets:[]},
        options:{
            animation:false,
            responsive:true,
            maintainAspectRatio:false,
            plugins:{legend:false},
            scales:{x:{display:false}}
        }
    });
});

// =======================
// UPDATE GRAPH
// =======================
function updateGraph(){
    if(!chart) return;
    if(!graphUpdateEnabled) return;

    chart.data.labels = Array.from({length: MAX_POINTS}, (_, i) => i);
    chart.data.datasets = selectedKeys.map((k, i) => ({
        label: k,
        data: historyData[k] || [],
        borderColor: COLORS[i % COLORS.length],
        backgroundColor: "transparent",
        tension: 0.2
    }));
    chart.update();
}

// =======================
// GRAPH TOGGLE
// =======================
const graphToggle = document.getElementById("graphToggle");
graphToggle.addEventListener("click", () => {
    graphUpdateEnabled = !graphUpdateEnabled;
    graphToggle.textContent = graphUpdateEnabled ? "⏸️" : "▶️";
});

// =======================
// PILLS
// =======================
const pillContainer = document.getElementById("pillContainer");
function renderPills() {
    if (!pillContainer) return;
    pillContainer.innerHTML = "";
    selectedKeys.forEach((key, i) => {
        const pill = document.createElement("div");
        pill.className = "pill";
        pill.textContent = key;
        pill.style.backgroundColor = COLORS[i % COLORS.length];
        pill.onclick = () => deselectKey(key);
        pillContainer.appendChild(pill);
    });
}

// =======================
// SELECT / DESELECT
// =======================
function selectKey(key){
    if(!selectedKeys.includes(key)){
        selectedKeys.push(key);
        historyData[key] = historyData[key] || [];
        const existingLength = selectedKeys.length > 1 ? historyData[selectedKeys[0]].length : 0;
        historyData[key] = Array(existingLength).fill(state[key] ?? 0);
    }
    renderPills();
    highlightTelemetry();
}

function deselectKey(key){
    selectedKeys = selectedKeys.filter(k => k !== key);
    renderPills();
    highlightTelemetry();
}

// =======================
// HIGHLIGHT TELEMETRY
// =======================
function highlightTelemetry() {
    const items = document.querySelectorAll("#telemetryPanel .telemetry-item");
    items.forEach(el => {
        const key = el.dataset.key;
        const selectedIndex = selectedKeys.indexOf(key);
        if (selectedIndex >= 0) {
            el.classList.add("selected");
            el.style.backgroundColor = COLORS[selectedIndex % COLORS.length];
        } else {
            el.classList.remove("selected");
            el.style.backgroundColor = "";
        }
    });
}

// =======================
// COMMANDS
// =======================
function sendCommand(cmd){
    log("CMD: "+cmd);
    if(cmd==="estop") log("!!! EMERGENCY STOP !!!","error");
}

// =======================
// TIME PERIOD DROPDOWN
// =======================
const timeSelect = document.getElementById("timePeriodSelect");
timeSelect.addEventListener("change", () => {
    const seconds = parseInt(timeSelect.value);
    MAX_POINTS = Math.floor(seconds * 1000 / updateInterval);

    selectedKeys.forEach(k => {
        const arr = historyData[k] || [];
        if (arr.length > MAX_POINTS) {
            historyData[k] = arr.slice(arr.length - MAX_POINTS);
        } else {
            while(historyData[k].length < MAX_POINTS){
                historyData[k].unshift(state[k] ?? 0);
            }
        }
    });
});

// =======================
// KEYBOARD SHORTCUTS
// =======================
window.addEventListener("keydown", (event) => {
    // ✅ Allow typing inside inputs
    const active = document.activeElement;
    if (active && (active.tagName === "INPUT" || active.tagName === "TEXTAREA")) {
        return;
    }

    event.preventDefault();

    if (event.key === " ") document.getElementById("estop").click();
    if (event.key === "Backspace") document.getElementById("enable").click();
    if (event.key === "Enter") document.getElementById("disable").click();
});

// =======================
// LOOPS
// =======================
setInterval(updateGraph, updateInterval);

// =======================
// CONFIG PANEL
// =======================
const configPanel = document.getElementById("configPanel");
let configState = {}; 

function ensureConfigElement(key, value, min, max){
    if(!document.getElementById("config_"+key)){
        const el = document.createElement("div");
        el.className = "config-item";
        el.id = "config_" + key;

        const label = document.createElement("span");
        label.textContent = key + ": ";
        el.appendChild(label);

        const input = document.createElement("input");
        input.type = "number";
        input.value = value;
        if(min !== null) input.min = min;
        if(max !== null) input.max = max;

        input.addEventListener("change", () => {
            input.value = Math.min(input.value, max);
            input.value = Math.max(input.value, min);
            sendConfig(key, parseFloat(input.value));
        });

        el.appendChild(input);
        configPanel.appendChild(el);
    }
}

ensureConfigElement("Test Config", 5, 0, 10);

// =======================
// WEBSOCKET WITH AUTO-RECONNECT
// =======================
let socket;

function connectWebSocket() {
    socket = new WebSocket("ws://" + window.location.host + "/ws");

    socket.addEventListener("open", () => {
        log("WebSocket connected at 'ws://" + window.location.host + "/ws'", "log");
        socket.send(JSON.stringify({type:"connect","msg":"Dashboard connected"}));
    });

    socket.addEventListener("message", (event) => handleMessage(event.data));

    socket.addEventListener("close", () => {
        log("WebSocket closed, retrying in 2s", "warn");
        setTimeout(connectWebSocket, 2000);
    });

    socket.addEventListener("error", (err) => {
        log("WebSocket error: " + err.message, "error");
        socket.close();
    });
}

connectWebSocket();

// =======================
// WEBSOCKET HANDLER
// =======================
function handleMessage(msg) {
    let obj;
    try { obj = JSON.parse(msg); } 
    catch(e){ log("Invalid JSON received","error"); return; }

    switch(obj.type){
        case "telemetry":
            onTelemetry(obj.data || {});
            break;
        case "pong":
            handlePong();
            break;
        case "log":
            log(obj.message, "log");
            break;
        case "warning":
            log(obj.message, "warn");
            break;
        case "error":
            log(obj.message, "error");
            break;
        case "configRequest":
            configState[obj.key] = obj.value;
            ensureConfigElement(obj.key, obj.value, obj.min, obj.max);
            log(`Config request received: ${obj.key} = ${obj.value}`, "log");
            break;
        default:
            log("Unknown message type: " + obj.type,"warn");
            break;
    }
}

// =======================
// PING
// =======================
var pingTime = 0;
function ping() {
    if(socket && socket.readyState === WebSocket.OPEN){
        pingTime = new Date();
        socket.send(JSON.stringify({type:"ping"}));
    } else {
        log("WebSocket not open for ping","warn");
    }
}
setInterval(ping, 500);

function handlePong() {
    const rtt = new Date() - pingTime;
    state["ping"] = rtt;
    ensureTelemetryElement("ping");
    onTelemetry({"ping": rtt});
    log("Ping RTT: "+rtt+"ms");
}

// =======================
// SEND CONFIG TO ESP32
// =======================
function sendConfig(key, value){
    configState[key] = value;
    const packet = JSON.stringify({type:"config", key:key, value:value});
    if(socket && socket.readyState === WebSocket.OPEN){
        socket.send(packet);
        log(`Config sent: ${key} = ${value}`, "log");
    } else {
        log(`Cannot send config, WebSocket closed: ${key} = ${value}`, "warn");
    }
}

// =======================
// SEND COMMAND PACKETS
// =======================
function buildCommandPacket(cmd){
    return JSON.stringify({type:"cmd",command:cmd});
}

// =======================
// CONTROLLER SUPPORT
// =======================

// Packet Structure (23 bytes, little-endian):
//   [0:1]   uint8   type           - Packet type (0x01 = input)
//   [1:3]   uint16  sequence       - Packet counter (0-65535)
//   [3:7]   uint32  timestamp      - milliseconds since epoch
//   [7:9]   int16   leftStickX     - Left joystick X axis (-32768 to 32767)
//   [9:11]  int16   leftStickY     - Left joystick Y axis (-32768 to 32767)
//   [11:13] int16   rightStickX    - Right joystick X axis (-32768 to 32767)
//   [13:15] int16   rightStickY    - Right joystick Y axis (-32768 to 32767)
//   [15:17] uint16  leftTrigger    - Left trigger (0-65535)
//   [17:19] uint16  rightTrigger   - Right trigger (0-65535)
//   [19:23] uint32  buttonMask     - Button bitmask (bit 0=A, 1=B, 2=X, 3=Y, etc.)
const PACKET_TYPE_INPUT = 0x01;

const controllerSelect = document.getElementById("controllerSelect");
const controllerStatus = document.getElementById("controllerStatus");
const controllerInfo = document.getElementById("controllerInfo");
const controllerPacketPre = document.getElementById("controllerPacket");
let selectedGamepadIndex = null;
let controllerSequence = 0;
let lastControllerSend = 0;

function getConnectedGamepads(){
    return Array.from(navigator.getGamepads ? navigator.getGamepads() : [])
        .filter(g => g && g.connected);
}

function scanGamepads(){
    const gamepads = getConnectedGamepads();
    if(controllerSelect){
        controllerSelect.innerHTML = "";
        if(gamepads.length === 0){
            controllerSelect.disabled = true;
            selectedGamepadIndex = null;
            controllerStatus.textContent = "No controller connected";
            updateControllerDisplay(null);
            return;
        }

        controllerSelect.disabled = false;
        gamepads.forEach((gamepad) => {
            const option = document.createElement("option");
            option.value = gamepad.index;
            option.textContent = `${gamepad.id} [${gamepad.mapping}]`;
            controllerSelect.appendChild(option);
        });

        if(selectedGamepadIndex === null || !gamepads.some(g => g.index === selectedGamepadIndex)){
            selectedGamepadIndex = gamepads[0].index;
        }

        controllerSelect.value = selectedGamepadIndex;
        controllerStatus.textContent = `${gamepads.length} controller${gamepads.length === 1 ? "" : "s"} connected`;
        updateControllerDisplay(gamepads.find(g => g.index === selectedGamepadIndex));
    }
}

if(controllerSelect){
    controllerSelect.addEventListener("change", (event) => {
        selectedGamepadIndex = parseInt(event.target.value, 10);
        updateControllerDisplay(getConnectedGamepads().find(g => g.index === selectedGamepadIndex));
    });
}

const refreshControllersButton = document.getElementById("refreshControllers");
if(refreshControllersButton){
    refreshControllersButton.addEventListener("click", scanGamepads);
}

function normalizeAxis(value){
    if(!isFinite(value)) return 0;
    const clamped = Math.max(-1, Math.min(1, value));
    return Math.round(clamped * 32767);
}

function normalizeTrigger(value){
    if(!isFinite(value)) return 0;
    let v = value;
    if(v < 0) v = (v + 1) / 2;
    v = Math.max(0, Math.min(1, v));
    return Math.round(v * 65535);
}

function buttonPressed(button){
    return !!button && (button.pressed || button.value > 0.5);
}

function buildButtonMap(buttons, mapping){
    const buttonMap = {};
    const standardNames = [
        "a","b","x","y",
        "lb","rb","lt","rt",
        "select","start","lstick","rstick",
        "dpadUp","dpadDown","dpadLeft","dpadRight",
        "home","share","touchpad"
    ];

    if(mapping === "standard"){
        standardNames.forEach((name, index) => {
            buttonMap[name] = buttonPressed(buttons[index]) ? 1 : 0;
        });
    } else {
        log(`Unsupported controller connected: ("${mapping})`, "warn");
    }

    buttonMap.dpadUp = buttonMap.dpadUp || 0;
    buttonMap.dpadDown = buttonMap.dpadDown || 0;
    buttonMap.dpadLeft = buttonMap.dpadLeft || 0;
    buttonMap.dpadRight = buttonMap.dpadRight || 0;
    buttonMap.buttonCount = buttons.length;
    return buttonMap;
}

function buildControllerPacket(gamepad){
    const gp = navigator.getGamepads()[gamepad.index] || gamepad;
    const rawAxes = gp.axes.map(v => Number(v.toFixed(4)));
    const rawButtons = gp.buttons.map(b => ({pressed: b.pressed, value: b.value, touched: b.touched}));
    const buttonBits = rawButtons.map(buttonPressed).map(val => val ? 1 : 0);
    const buttonMask = buttonBits.reduce((mask, bit, index) => {
        if(index >= 32) return mask;
        return mask | (bit << index);
    }, 0);

    const leftStickX = normalizeAxis(rawAxes[0] ?? 0);
    const leftStickY = normalizeAxis(rawAxes[1] ?? 0);
    const rightStickX = normalizeAxis(rawAxes[2] ?? 0);
    const rightStickY = normalizeAxis(rawAxes[3] ?? 0);
    const leftTrigger = normalizeTrigger(rawButtons[6]?.value ?? rawAxes[4] ?? 0);
    const rightTrigger = normalizeTrigger(rawButtons[7]?.value ?? rawAxes[5] ?? 0);

    return {
        controllerIndex: gp.index,
        id: gp.id,
        mapping: gp.mapping,
        sequence: controllerSequence = (controllerSequence + 1) & 0xffff,
        timestamp: Date.now(),
        axes: {
            leftStickX,
            leftStickY,
            rightStickX,
            rightStickY,
            extraAxes: rawAxes.slice(4).map(normalizeAxis)
        },
        triggers: {
            left: leftTrigger,
            right: rightTrigger
        },
        buttons: buildButtonMap(rawButtons, gp.mapping),
        buttonMask,
        buttonBits,
        rawAxes,
        rawButtons,
        packetBytes: [
            leftStickX,
            leftStickY,
            rightStickX,
            rightStickY,
            leftTrigger,
            rightTrigger,
            buttonMask
        ]
    };
}

function buildControllerPacketBuffer(packet){
    const buffer = new ArrayBuffer(23);
    const view = new DataView(buffer);
    view.setUint8(0, PACKET_TYPE_INPUT);
    view.setUint16(1, packet.sequence, true);
    view.setUint32(3, packet.timestamp, true);
    view.setInt16(7, packet.axes.leftStickX, true);
    view.setInt16(9, packet.axes.leftStickY, true);
    view.setInt16(11, packet.axes.rightStickX, true);
    view.setInt16(13, packet.axes.rightStickY, true);
    view.setUint16(15, packet.triggers.left, true);
    view.setUint16(17, packet.triggers.right, true);
    view.setUint32(19, packet.buttonMask >>> 0, true);
    return buffer;
}

function updateControllerDisplay(gamepad){
    if(!gamepad){
        if(controllerInfo) controllerInfo.textContent = "No controller connected";
        if(controllerPacketPre) controllerPacketPre.textContent = "Waiting for gamepad data...";
        return;
    }

    const packet = buildControllerPacket(gamepad);
    if(controllerInfo){
        controllerInfo.textContent =
            `Selected: ${gamepad.id}\n` +
            `Mapping: ${gamepad.mapping}\n` +
            `Index: ${gamepad.index}\n` +
            `Buttons: ${gamepad.buttons.length}  Axes: ${gamepad.axes.length}`;
    }
    if(controllerPacketPre){
        controllerPacketPre.textContent = JSON.stringify(packet, null, 2);
    }
    sendControllerPacketBuffer(buildControllerPacketBuffer(packet));
}

function sendControllerPacketBuffer(buffer){
    if(socket && socket.readyState === WebSocket.OPEN){
        socket.send(buffer);
    } else {
        log("Cannot send controller packet because WebSocket is closed", "warn");
    }
}

function gamepadLoop(timestamp){
    if(timestamp - lastControllerSend >= updateInterval){
        const current = getConnectedGamepads().find(g => g.index === selectedGamepadIndex);
        if(current){
            updateControllerDisplay(current);
        }
        lastControllerSend = timestamp;
    }
    requestAnimationFrame(gamepadLoop);
}

window.addEventListener("gamepadconnected", (event) => {
    log(`Controller connected: ${event.gamepad.id}`, "log");
    scanGamepads();
});

window.addEventListener("gamepaddisconnected", (event) => {
    log(`Controller disconnected: ${event.gamepad.id}`, "warn");
    scanGamepads();
});

scanGamepads();
requestAnimationFrame(gamepadLoop);

const fakeTelemetry = {
    "motor.leftSpeed": 50.0,
    "motor.rightSpeed": 48.5,
    "sensor.temp": 25.2,
    "sensor.pressure": 1.2,
    "battery.voltage": 11.8,
    "ping": 42,
    "gps.latitude": 37.7749,
    "gps.longitude": -122.4194,
    "imu.accelX": 0.02,
    "imu.accelY": -0.01,
    "imu.accelZ": 0.98,
    "imu.gyroX": 0.1,
    "imu.gyroY": -0.05,
    "imu.gyroZ": 0.0,
    "servo.armAngle": 45,
    "servo.gripperPos": 0.7
};

// Add fake telemetry once
onTelemetry(fakeTelemetry);
