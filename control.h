#ifndef CONTROL_H
#define CONTROL_H

const char webpage[] PROGMEM = R"====(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<title>Seră - Control Pompa</title>
<style>
    body {
        font-family: Arial;
        background: #f0f0f0;
        text-align: center;
        padding-top: 40px;
    }
    .container {
        background: white;
        width: 300px;
        margin: auto;
        padding: 20px;
        border-radius: 10px;
        box-shadow: 0 0 10px #aaa;
    }
    button {
        width: 100%;
        padding: 15px;
        font-size: 20px;
        margin-top: 20px;
        border-radius: 10px;
        border: none;
    }
    #onBtn { background: #4CAF50; color: white; }
    #offBtn { background: #F44336; color: white; }
    #moisture { font-size: 40px; margin-top: 20px; color: #333; }
</style>
</head>
<body>
<div class="container">
    <h2>Control Sera</h2>
    <div id="moisture">-- %</div>
    <button id="onBtn" onclick="pumpOn()">Pompa ON</button>
    <button id="offBtn" onclick="pumpOff()">Pompa OFF</button>
</div>
<script>
function pumpOn() { fetch("/pump?state=1"); }
function pumpOff() { fetch("/pump?state=0"); }
function updateMoisture() {
    fetch("/moisture")
        .then(response => response.text())
        .then(value => { document.getElementById("moisture").innerHTML = value + " %"; });
}
setInterval(updateMoisture, 1000);
</script>
</body>
</html>
)====";

#endif
