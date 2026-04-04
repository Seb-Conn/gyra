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
    if(cmd==="estop") log("!!! EMERGENCY STOP ACTIVATED !!!","error");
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
        log("WebSocket connected", "log");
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
        case "warning":
        case "error":
            log(obj.message, obj.type);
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
