# ESP32 Mobile OS

A phone-style OS for the **ESP32 Dev Module**. The ESP32 serves the whole interface
(lock screen, home screen, 10 apps) over Wi-Fi, so any phone or PC browser becomes its screen.

## Apps
| App | What it does |
|---|---|
| Monitor | Live heap, Wi-Fi RSSI, chip temperature graphs + device info |
| GPIO | Set pins to IN / OUT / PWM, toggle, slide, read inputs live |
| Terminal | `help`, `info`, `gpio 2 1`, `pwm 2 128`, `scan`, `ls`, `cat`, `reboot` ... |
| Files | Browse, create, edit, delete files in on-board flash (LittleFS) |
| Notes | Auto-saving notepad (`/notes.txt`) |
| Torch | On-board LED (GPIO2) with PWM brightness |
| Clock | NTP time (set `GMT_OFFSET_SEC` in the sketch; default India UTC+5:30) |
| Calc | Calculator |
| Update | Upload a new `.bin` from the browser (OTA) |
| Settings | Scan and join Wi-Fi, change PIN, lock, reboot |

## Install (Arduino IDE)
1. Install **ESP32 board support** (Boards Manager, "esp32 by Espressif", 2.x or 3.x).
2. Put `ESP32_MobileOS.ino` and `index_html.h` in a folder named `ESP32_MobileOS`.
3. Board: **ESP32 Dev Module**, partition scheme: **Default 4MB with spiffs** (a "Minimal SPIFFS" scheme with OTA also works).
4. Upload. No extra libraries needed.

## First boot
1. Join the hotspot **ESP32-OS** (password `esp32os123`).
2. Open **http://192.168.4.1**, unlock with PIN **1234**.
3. Settings, Scan networks, tap your Wi-Fi, enter the password. The board reboots and joins it.
4. Open **http://esp32os.local** (or the IP shown in Serial Monitor / Settings) from any device on that network.
5. Change the PIN in Settings straight away.

## Remote access (from anywhere on the internet)
The ESP32 itself only speaks plain HTTP on your LAN. To reach it remotely, put a secure tunnel in front of it. Best options, safest first:

1. **Tailscale (recommended)** - install on your phone and on any always-on device on the same LAN (Raspberry Pi, PC, router). Enable "subnet routing" for your LAN, then open `http://<esp32-ip>` from anywhere. Nothing is exposed publicly.
2. **Cloudflare Tunnel** - run `cloudflared` on a Pi/PC at home, point a hostname at `http://<esp32-ip>:80`. You get HTTPS and can add Cloudflare Access login on top.
3. **Port forwarding + DDNS** - works, but the PIN travels in plain HTTP. Only do this behind an HTTPS reverse proxy (Caddy / nginx).

Give the ESP32 a fixed IP (DHCP reservation in your router) so the tunnel target never changes.

## Security notes
- Every API call needs a session token from the PIN login; 5 wrong PINs lock logins for 30 s.
- Changing the PIN signs out all sessions.
- Do not expose port 80 of the ESP32 directly to the internet.
- GPIO 0, 12 and flash pins 6-11 are blocked so a stray click cannot brick boot.

## HTTP API (header `X-Auth: <token>` from `/api/login`)
`POST /api/login` pin | `GET /api/sys` | `GET|POST /api/gpio` p,m,v | `GET /api/scan` | `POST /api/wifi` ssid,pass |
`POST /api/pin` | `POST /api/term` c | `GET /api/fs` | `GET /api/fs/read?path=` | `POST /api/fs/write` path,data |
`POST /api/fs/del` path | `POST /api/update` (multipart `.bin`) | `POST /api/reboot`

## Adding your own app
In `index_html.h` add an entry to the `APPS` array and write `function appMyThing(b){ b.innerHTML='...'; }`
(return a cleanup function if you start timers). Add a route in `setup()` if it needs new firmware features
(sensors, relays, servos, a camera stream, etc.).
