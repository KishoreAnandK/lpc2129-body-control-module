# LPC2129 Body Control Module

A **Body Control Module (BCM)** implementation developed for the **LPC2129 ARM7-based microcontroller development board** by [RhydoLABZ](https://www.rhydolabz.com). This project simulates core automotive body control functionalities by establishing ECU-style communication over a **CAN (Controller Area Network) bus**, demonstrating real-world embedded communication protocols on bare-metal hardware.

## Overview

The system consists of **four LPC2129 nodes** interconnected via a CAN bus — one transmitter and three receivers — collectively simulating automotive subsystems such as turn indicators and a wiper motor.

## Hardware Platform

| Detail | Specification |
|---|---|
| Board | RhydoLABZ LPC2129 Development Board |
| Microcontroller | NXP LPC2129 |
| Architecture | ARM7TDMI (ARMv7) |
| Communication | CAN Protocol / CAN Bus |
| Core Language | Embedded C |

## System Architecture

### TX Node — Transmitter
The transmitter node serves as the control unit. It features a **16×2 alphanumeric LCD interfaced in 4-bit mode** along with three push buttons:

| Button | Action on TX Node (LCD) | CAN Message Sent To |
|---|---|---|
| BTN 1 | Displays blinking `←` arrow | RX Node 1 |
| BTN 2 | Displays blinking `→` arrow | RX Node 2 |
| BTN 3 | Displays `"Wiper ON"` string | RX Node 3 |

### RX Node 1 — Left Indicator
Upon receiving a CAN message from the TX node, this node blinks its onboard LED — simulating a vehicle's **left turn indicator lamp**. The LCD arrow on the TX node blinks in sync with this LED.

### RX Node 2 — Right Indicator
Mirrors the behaviour of RX Node 1 for the **right turn indicator**, with the corresponding right arrow displayed on the TX node's LCD.

### RX Node 3 — Wiper Motor
Upon receiving a CAN message, this node drives a **DC motor via an L293D motor driver IC** for a set duration — simulating the operation of a **vehicle's wiper motor**.

## Project Status

> ⚠️ **The source code is currently under maintenance and will be made available shortly. Stay tuned for updates.**
