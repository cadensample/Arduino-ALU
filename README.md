# Arduino-ALU

## Overview

A 4-bit ALU built on an Arduino Nano. Inputs are entered with a joystick module and shown on an OLED screen. The ALU performs three operations and displays the result along with status flags.

## Goals

- Get familiar with the OLED display module
- Debounce the joystick module
- Gain experience designing and assembling a custom PCB

## Components

- Arduino Nano
- KY-023 dual-axis joystick module
- SSD1306 128x64 I2C OLED display module
- Custom PCB (in progress)

## Features

- Joystick-based input
- Add, subtract and bitwise AND operations
- Carry and overflow flags
- Computes results bit by bit, similar to hardware logic

## Libraries

- `Wire.h`
- `Adafruit_GFX.h`
- `Adafruit_SSD1306.h`

## Status

Breadboard prototype complete. PCB assembly pending.
