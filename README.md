<div align="center">

# Aura3D — Indoor Positioning System

**Real-time 3D & 2D wireless tracking on a 40 × 60 × 30 cm arena using ESP-NOW RSSI + weighted averages**

[![Hardware](https://img.shields.io/badge/Hardware-ESP8266%20%2B%20ESP32-00f0ff?style=for-the-badge)](#hardware-architecture)
[![Protocol](https://img.shields.io/badge/Protocol-ESP--NOW%20Ch.1-00ff88?style=for-the-badge)](#how-it-works)
[![Math](https://img.shields.io/badge/Level-Class%2010%20Coord%20Geometry-d946ef?style=for-the-badge)](#math-behind-it)

<br />

<img src="./assets/wall-poster.png" alt="Aura3D Telemetry Banner" width="900" />

</div>

---

## At a Glance

| Metric | Aura3D (5-Anchor) | Aura2D (Class 8 Demo) |
| :--- | :--- | :--- |
| **Arena** | `40 × 60 × 30 cm` | `40 × 60 cm` flat floor |
| **Anchors** | 4 floor corners + `A4` center tower | 4 floor corners (`A1–A4`) |
| **Output** | `(X, Y, Z)` + live 3D web view | `(X, Y)` + live 2D web view |
| **Packet Rate** | ~18–21 pps per node (~25 Hz loop) | ~18–21 pps per node (~25 Hz loop) |

---

## Hardware & Printables

<table>
  <tr>
    <td width="50%" align="center">
      <img src="./assets/floor-grid.png" alt="40x60 cm Floor Grid" /><br />
      <sub><b>40 × 60 cm Coordinate Mat</b></sub>
    </td>
    <td width="50%" align="center">
      <img src="./assets/tower-wrap.png" alt="30 cm Z-Tower Wrap" /><br />
      <sub><b>A4 Tower Ruler Wrap (0–30 cm)</b></sub>
    </td>
  </tr>
  <tr>
    <td width="50%" align="center">
      <img src="./assets/anchor-tags.png" alt="Printable Node Tags" /><br />
      <sub><b>Color-Coded ESP Tags</b></sub>
    </td>
    <td width="50%" align="center">
      <img src="./assets/hardware-model.jpg" alt="Physical Arena Build" /><br />
      <sub><b>Physical Test Arena</b></sub>
    </td>
  </tr>
</table>

---

## How It Works

1. **Staggered Beacons:** Five ESP8266 anchors broadcast a 1-byte `anchorId` on Wi-Fi Channel 1 with small ID offsets so packets collide less often.
2. **RSSI Filtering:** The ESP32 receiver reads `rx_ctrl->rssi`, smooths jitter with an EMA filter, and drops any anchor silent for `> 1.2s`.
3. **Weighted Position:** Signal attenuation estimates approximate range, and inverse-distance weights pull `(X, Y, Z)` toward stronger nodes.

## Math Behind It

- **Distance intuition:** Extension of coordinate distance into 3D space (inferred from RSSI via log-distance path loss).
- **Weighted average (Section Formula link):**

$$\text{Coord} = \frac{\sum (w_i \cdot p_i)}{\sum w_i}$$

## Repo Layout

```text
├── assets/       # Floor mat, tower wrap, tags, photos
├── dashboard/    # aura3d_dashboard.html & aura2d_dashboard.html
└── firmware/     # esp8266_anchor_tx & esp32_receiver_rx
