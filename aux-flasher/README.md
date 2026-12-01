# Aux-light flasher (ESP32) — no factory wiring touched

A small standalone box that flashes **dedicated LED aux lights** you add (pods or a bar) in
wig-wag / police patterns. It is **not** wired to any factory light, so it can't affect the
truck's own headlights, signals, or the BCM. The only connections to the truck are a fused 12 V
feed and a ground.

This is independent of the dash. The dash keeps doing all its read-only data; this box just
handles flashing.

## How it flashes without touching factory lights

Each aux light gets its **+12 V** straight from a fused feed. Its **ground** runs through a
MOSFET channel. The ESP32 switches that ground on and off to flash the light ("low-side
switching"). Four channels = four corners, which is enough for every pattern.

```
            +12V (ignition-switched, fused)
              │
      ┌───────┼───────────────┬───────────┬───────────┬───────────┐
      │       │               │           │           │           │
   buck 12→5  │            fuse│        fuse│        fuse│       fuse│
      │       │            [FL pod]+    [FR pod]+   [RL pod]+   [RR pod]+
    ESP32 5V  │               │           │           │           │
      │       │            [FL pod]-   [FR pod]-   [RL pod]-   [RR pod]-
      │       │               │           │           │           │
   GPIO13──────────gate──► MOSFET ch1    ch2         ch3         ch4
   GPIO12──────────gate──────────────────┘(gate)      │(gate)     │(gate)
   GPIO14──────────gate───────────────────────────────┘           │
   GPIO27──────────gate───────────────────────────────────────────┘
      │                        └── all MOSFET sources ──► GND
   GPIO33──[button]──GND        (common ground: ESP32, MOSFET module, battery −/chassis)
   GPIO32──[arm switch]──GND
```

## Parts

| Part | Notes |
|---|---|
| ESP32 dev board | The HiLetgo ESP-WROOM-32 you looked at is fine — no CAN needed here |
| 4-channel MOSFET switch module | For LED pods (1–3 A each). For a big light bar (10 A+), use automotive relays or one high-current MOSFET per channel instead |
| 12 V → 5 V buck converter (3 A) | Powers the ESP32 |
| 4× LED aux lights | 4 pods (one per corner) gives every pattern; 2 pods = left/right only |
| Add-a-fuse tap | Take **ignition-switched** 12 V from the cabin fuse box, so it can't run key-off |
| Inline fuses | One main (10–15 A) at the battery, plus one per light sized to that light |
| Arm switch (SPST) + momentary button | Arm = enable; button = change pattern |
| 16–18 AWG wire (light power), 22 AWG (signals), crimps, heat-shrink, ground ring | |

## Pin map

| ESP32 pin | Wire to |
|---|---|
| GPIO13 | MOSFET ch1 → front-left light |
| GPIO12 | MOSFET ch2 → front-right light |
| GPIO14 | MOSFET ch3 → rear-left light |
| GPIO27 | MOSFET ch4 → rear-right light |
| GPIO33 | Button → GND |
| GPIO32 | Arm switch → GND |
| 5V / GND | From the buck converter |

Avoid GPIO 0, 2, 15 (boot pins) and 34–39 (input-only) if you re-pin.

## Flashing the firmware

1. Arduino IDE → Boards Manager → install **esp32** (Espressif).
2. Select **ESP32 Dev Module**, pick the COM port.
3. Open `aux_flasher.ino`, click Upload.
4. If your MOSFET/relay module turns on with a **LOW** input, set `ACTIVE_LOW = true` at the top.

## Using it

- **Arm switch closed** = ready. Open = everything off, always.
- **Short press** the button to step through: wig-wag → police cross → side-to-side → flash → strobe → chase → off → (repeat).
- **Hold** the button (~0.6 s) = all off.

Patterns and speeds live in the step tables near the top of `aux_flasher.ino` — easy to retime or
add your own. The timings match the ones we built in the dash.

## Safety

- **Fuse everything.** Main fuse within ~15 cm of the battery.
- **Ignition-switched feed** so it can never run with the key out and drain the battery.
- The arm switch means patterns never start on their own — mount it where only you reach it.
- Keep the flashing for off-road / private land; headlight-style flashing on public roads is an
  offence in most places, Saudi Arabia included.
