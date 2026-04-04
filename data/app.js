// =======================
// STATE
// =======================
let state = {};
let selectedKeys = [];
const telemetryItems = ["imu.angle","motor.speed","control.setpoint","battery.voltage","ping"];
let historyData = {};
let MAX_POINTS = 60; // will adjust based on time period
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

// =======================
// GRAPH TOGGLE
// =======================
const graphToggle = document.getElementById("graphToggle");
graphToggle.addEventListener("click", () => {
    graphUpdateEnabled = !graphUpdateEnabled;
    graphToggle.textContent = graphUpdateEnabled ? "⏸️" : "▶️";
});

function log(msg,type="log"){
    const div=document.createElement("div");
    div.className=type;
    div.textContent="> "+msg;
    const consoleEl=document.getElementById("console");
    consoleEl.appendChild(div);
    if(autoScrollEnabled) consoleEl.scrollTop = consoleEl.scrollHeight;
}

// =======================
// FAKE TELEMETRY
// =======================
function fakeTelemetry(){
    const t=Date.now()/500;
    return {
        "imu.angle": Math.sin(t)*15,
        "motor.speed": Math.abs(Math.sin(t/2)*50),
        "control.setpoint": Math.sin(t/3)*10,
        "battery.voltage": 12+Math.sin(t/10),
        "ping": Math.floor(Math.random()*30)
    };
}

// =======================
// DASHBOARD UPDATE
// =======================
function onTelemetry(data){
    Object.assign(state,data);
    document.getElementById("angle").innerText=state["imu.angle"].toFixed(2);
    document.getElementById("speed").innerText=state["motor.speed"].toFixed(2);
    document.getElementById("setpoint").innerText=state["control.setpoint"].toFixed(2);
    document.getElementById("batteryDisplay").innerText=state["battery.voltage"].toFixed(2);
    document.getElementById("pingDisplay").innerText=state["ping"];

    selectedKeys.forEach(k=>{
        if(!historyData[k]) historyData[k]=[];
        historyData[k].push(state[k]);
        if(historyData[k].length>MAX_POINTS) historyData[k].shift();
    });

    // pad new keys
    selectedKeys.forEach(k=>{
        while(historyData[k].length<MAX_POINTS){
            historyData[k].unshift(state[k]??0);
        }
    });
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
    if(!chart || !graphUpdateEnabled) return;
    chart.data.labels=Array.from({length:MAX_POINTS},(_,i)=>i);
    chart.data.datasets=selectedKeys.map((k,i)=>({
        label:k,
        data:historyData[k],
        borderColor:COLORS[i%COLORS.length],
        backgroundColor:"transparent",
        tension:0.2
    }));
    chart.update();
}

// =======================
// PILLS
// =======================
const pillContainer = document.getElementById("pillContainer");
function renderPills() {
    if (!pillContainer) return; // Skip if element doesn't exist
    pillContainer.innerHTML = "";
    selectedKeys.forEach((key, i) => {
        const pill = document.createElement("div");
        pill.className = "pill";
        pill.textContent = key;
        // MATCH COLOR TO GRAPH LINE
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
        historyData[key]=historyData[key]||[];
        const existingLength=selectedKeys.length>1?historyData[selectedKeys[0]].length:0;
        historyData[key]=Array(existingLength).fill(state[key]??0);
    }
    highlightTelemetry();
}

function deselectKey(key){
    selectedKeys=selectedKeys.filter(k=>k!==key);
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
            el.style.backgroundColor = ""; // reset
        }
    });
}

document.querySelectorAll("#telemetryPanel .telemetry-item").forEach(el=>{
    el.addEventListener("click",()=>{
        const key=el.dataset.key;
        selectedKeys.includes(key)?deselectKey(key):selectKey(key);
    });
});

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

    // trim or pad existing history arrays
    selectedKeys.forEach(k=>{
        const arr = historyData[k] || [];
        if (arr.length > MAX_POINTS) {
            // keep latest values
            historyData[k] = arr.slice(arr.length - MAX_POINTS);
        } else {
            while(historyData[k].length < MAX_POINTS){
                historyData[k].unshift(state[k] ?? 0);
            }
        }
    });
});

//========================
// KEYBOARD SHORTCUTS
//========================
window.addEventListener("keydown", (event) => {
    event.preventDefault(); // prevent scrolling, double press, etc.

    if (event.key === " ") document.getElementById("estop").click();
    if (event.key === "Backspace") document.getElementById("enable").click();
    if (event.key === "Enter") document.getElementById("disable").click();
})

// =======================
// LOOPS
// =======================
setInterval(()=>onTelemetry(fakeTelemetry()),updateInterval);
setInterval(updateGraph,updateInterval);
setInterval(()=>{
    log("Heartbeat OK");
    if(Math.random()<0.3) log("Warning: tilt high","warn");
},2000);

// =======================
// SETUP WEBSOCKETS
// =======================
const socket = new WebSocket("ws://" + window.location.host + "/ws");

socket.addEventListener("open", (event) => {
    socket.send("Dashboard connected");
});

socket.addEventListener("message", (event) => {
    handleMessage(event.data);
});

// =======================
// RECEIVE WEBSOCKETS
// =======================

function handleMessage(msg) {
    const obj = JSON.parse(msg);

    switch (obj.type) {
        case "pong":
            handlePong();        
        default:
            break;
    }
}

function handlePong() {
    const currentTime = new Date();
    const rtt = currentTime - pingTime;

    sendCommand(rtt);
}

// =======================
// SEND WEBSOCKETS
// =======================

var pingTime = 0;

setInterval(ping,500);

function buildConfigPacket(k, v) {
    var obj = {type: "configUpdate", key: k, value: v}

    const json = JSON.stringify(obj);
    return json;
}

function buildInputPacket() {

}

function buildCommandPacket(cmd) {
    var obj = {type: "cmd", command: cmd}

    const json = JSON.stringify(obj);
    return json;
}

function ping() {
    var obj = {type: "ping"}
    const json = JSON.stringify(obj);

    pingTime = new Date(); //current time
    socket.send(json);
}

function sendMessage(msg) {
    socket.send(msg)
}