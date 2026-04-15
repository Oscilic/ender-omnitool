let panelOn = false;

function togglePanel() {
    panelOn = !panelOn;

    for (let i = 1; i <= 6; i++) {
        const led = document.getElementById("led" + i);
        led.style.background = panelOn ? "#ff0000" : "#400";
        led.style.boxShadow = panelOn
            ? "0 0 12px #ff0000"
            : "0 0 8px #800";
    }

    fetch("/panel/" + (panelOn ? "on" : "off"));
}

function refreshStatus() {
    fetch("/status")
        .then(response => response.json())
        .then(data => {
            document.getElementById("tool-status").innerText = data.tool;
            document.getElementById("wifi-status").innerText = data.wifi;
            document.getElementById("ota-status").innerText = data.ota;
        });
}