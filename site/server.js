// Minimal server for hardware.delicsouza.com
// Receives readings from the ESP32 and serves a live dashboard.
// Run: API_KEY=your-secret PORT=3000 node server.js
// Requires Node 18+. No dependencies.

const http = require('http');
const fs = require('fs');
const path = require('path');

const PORT = process.env.PORT || 3000;
const API_KEY = process.env.API_KEY;
if (!API_KEY) {
  console.error('Set API_KEY before starting the server.');
  process.exit(1);
}

let latest = null; // { tempC, humidity, receivedAt }

function send(res, status, type, body) {
  res.writeHead(status, { 'Content-Type': type, 'Cache-Control': 'no-store' });
  res.end(body);
}

http
  .createServer((req, res) => {
    if (req.method === 'POST' && req.url === '/api/readings') {
      if (req.headers['x-api-key'] !== API_KEY) {
        return send(res, 401, 'application/json', '{"error":"unauthorized"}');
      }
      let raw = '';
      req.on('data', (chunk) => {
        raw += chunk;
        if (raw.length > 1024) req.destroy(); // reject oversized bodies
      });
      req.on('end', () => {
        try {
          const d = JSON.parse(raw);
          if (typeof d.tempC !== 'number' || typeof d.humidity !== 'number') throw new Error();
          latest = { tempC: d.tempC, humidity: d.humidity, receivedAt: Date.now() };
          send(res, 201, 'application/json', '{"ok":true}');
        } catch {
          send(res, 400, 'application/json', '{"error":"bad json"}');
        }
      });
      return;
    }

    if (req.method === 'GET' && req.url === '/api/latest') {
      const body = latest
        ? { ...latest, ageMs: Date.now() - latest.receivedAt }
        : { tempC: null, humidity: null, ageMs: null };
      return send(res, 200, 'application/json', JSON.stringify(body));
    }

    if (req.method === 'GET' && (req.url === '/' || req.url === '/index.html')) {
      const file = path.join(__dirname, 'public', 'index.html');
      return send(res, 200, 'text/html', fs.readFileSync(file));
    }

    send(res, 404, 'text/plain', 'Not found');
  })
  .listen(PORT, () => console.log(`Listening on port ${PORT}`));
