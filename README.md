# Aura3D — Indoor Positioning Prototype

Local wireless positioning prototype using ESP8266 anchors, an ESP32 receiver, and a browser-based dashboard.

## Hardware & Printables
![Anchor Tags](./assets/anchor-tags.png)
![Floor Grid](./assets/floor-grid.png)
![Wall Poster](./assets/wall-poster.png)
![Tower Wrap](./assets/tower-wrap.png)

## Physical Build
![Physical Model](./assets/hardware-model.jpg)

## Quick Start
1. Flash `firmware/esp8266_anchor_tx/esp8266_anchor_tx.ino` to each anchor with its unique ID.
2. Flash `firmware/esp32_receiver_rx/esp32_receiver_rx.ino` to the receiver.
3. Open `dashboard/aura3d_dashboard.html` in Chrome or Edge (9600 baud Web Serial, or use Demo Mode).
