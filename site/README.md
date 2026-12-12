# hardware.delicsouza.com server

Receives readings from the ESP32 every 10 seconds and shows them on a live page.

## Run it
```
API_KEY=your-secret PORT=3000 node server.js
```
Requires Node.js 18 or newer. No npm install needed.

## Endpoints
- `POST /api/readings` with header `X-API-Key` and JSON `{"tempC":22.5,"humidity":45.0}`
- `GET /api/latest` returns the most recent reading as JSON
- `GET /` shows the dashboard

## Connect the ESP32
In `src/secrets.h`, set `HUB_URL` to `https://hardware.delicsouza.com/api/readings` and `HUB_API_KEY` to the same value as `API_KEY`.

## Hosting
The server needs to run on the machine behind hardware.delicsouza.com, behind HTTPS. Point the domain at it with a reverse proxy such as nginx or Caddy, and forward to the `PORT` above.

Note: readings are kept in memory only, so a restart clears the last reading until the next upload.
