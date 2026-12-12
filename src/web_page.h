#pragma once
// Single-page dashboard served by the ESP32. Polls /data once per second.

static const char WEB_PAGE[] PROGMEM = R"HTML(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>DHT22 Sensor</title>
<style>
  body { font-family: system-ui, sans-serif; background: #f4f6f8; color: #222;
         display: flex; justify-content: center; padding: 2rem; margin: 0; }
  .card { background: #fff; border-radius: 12px; box-shadow: 0 2px 8px rgba(0,0,0,.1);
          padding: 2rem; min-width: 280px; text-align: center; }
  h1 { font-size: 1.2rem; margin: 0 0 1.5rem; color: #555; }
  .reading { margin: 1rem 0; }
  .value { font-size: 3rem; font-weight: 600; }
  .label { font-size: .9rem; color: #777; text-transform: uppercase; letter-spacing: .05em; }
  .status { margin-top: 1.5rem; font-size: .85rem; color: #999; }
  .error { color: #c0392b; }
</style>
</head>
<body>
<div class="card">
  <h1>DHT22 Sensor</h1>
  <div class="reading">
    <div class="value" id="temp">--</div>
    <div class="label">Temperature (&deg;C)</div>
  </div>
  <div class="reading">
    <div class="value" id="hum">--</div>
    <div class="label">Humidity (%)</div>
  </div>
  <div class="status" id="status">Connecting...</div>
</div>
<script>
  async function refresh() {
    const status = document.getElementById('status');
    try {
      const r = await fetch('/data', { cache: 'no-store' });
      const d = await r.json();
      if (d.tempC === null) {
        status.textContent = 'Waiting for first reading...';
        status.className = 'status';
        return;
      }
      document.getElementById('temp').textContent = d.tempC.toFixed(1);
      document.getElementById('hum').textContent = d.humidity.toFixed(1);
      status.textContent = 'Updated ' + Math.round(d.ageMs / 1000) + 's ago';
      status.className = 'status';
    } catch (e) {
      status.textContent = 'Connection lost';
      status.className = 'status error';
    }
  }
  refresh();
  setInterval(refresh, 1000);
</script>
</body>
</html>
)HTML";
