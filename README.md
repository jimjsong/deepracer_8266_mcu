# DeepRacer ESP8266 NodeMCU v3 ESC Control

Arduino code for controlling an RC car using NodeMCU v3 (ESP8266) with Electronic Speed Controllers (ESCs).

## Hardware Requirements

- **NodeMCU v3** (ESP8266-based development board)
- **ESCs/Servos** for throttle and steering control
- **RC Car chassis** with compatible motor/servo setup

## Pin Configuration

| Function | Pin | GPIO | ESC Connection |
|----------|-----|------|----------------|
| Throttle | D1  | GPIO5| White/Yellow wire |
| Steering | D2  | GPIO4| White/Yellow wire |
| Auxiliary| D3  | GPIO0| White/Yellow wire |

## Wiring

For each ESC/Servo:
- **White/Yellow** → Signal pin (D1, D2, or D3)
- **Black/Brown** → GND
- **Red** → 3.3V or 5V (depending on servo requirements)

## Setup

1. Install the **Servo library** in Arduino IDE
2. Select **NodeMCU 1.0 (ESP-12E Module)** as your board
3. Upload the code to your NodeMCU v3
4. Open Serial Monitor at **115200 baud**

## Serial Commands

### Basic Controls
- `f` - Forward
- `b` - Backward
- `l` - Left turn
- `r` - Right turn
- `s` - Stop (all neutral)

### Speed Variants
- `1` - Slow forward
- `2` - Fast forward
- `3` - Slow reverse
- `4` - Fast reverse

### Auxiliary & Testing
- `a` - Auxiliary ON
- `z` - Auxiliary OFF
- `t` - Test throttle signal sweep
- `u` - Test steering signal sweep

## PWM Signal Values

The code uses standard RC PWM signals:
- **1500μs** - Neutral position
- **1300-1400μs** - One direction (forward/right)
- **1600-1700μs** - Opposite direction (backward/left)

## Troubleshooting

If directions are reversed:
1. Check your ESC/servo wiring
2. Verify motor connections to ESC
3. Some ESCs may require calibration

## Features

- Serial command interface for easy testing
- Multiple speed levels for precise control
- Built-in signal sweep tests for calibration
- Auxiliary channel for additional features

## Getting Started

1. Power on the NodeMCU v3
2. Wait for "Ready!" message in Serial Monitor
3. Send commands via Serial Monitor
4. Use `s` to stop all motors safely
