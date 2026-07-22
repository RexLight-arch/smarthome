# Smart Home Care Monitoring System

An AIoT home-care monitoring gateway built on Orange Pi Zero 2 and embedded Linux.

The system connects environmental sensors, household actuators, a voice module, face authentication, a cloud MQTT broker, and a Qt desktop client. It provides local automation, abnormal-condition alerts, remote control, and device-to-cloud data reporting for home-care scenarios.

## Key Features

- Temperature and humidity monitoring
- Gas and flame detection
- GPIO control of lights, fan, door lock, buzzer, and other actuators
- Offline voice-command input and status announcements through a serial module
- Face-authenticated door access through the CPython C API
- Local OLED, voice, and buzzer alerts
- MQTT/JSON telemetry and alarm publishing
- TCP long-connection command channel with keepalive
- Qt desktop client for status display and device control

## Technology Stack

| Area | Technologies |
| --- | --- |
| Platform | Orange Pi Zero 2, Embedded Linux |
| Languages | C, C++, Python |
| Device access | GPIO, UART, I2C, wiringPi |
| Concurrency and IPC | pthread, mutexes, POSIX message queues |
| Networking | TCP sockets, SO_KEEPALIVE, MQTT |
| Cloud data | Paho MQTT C, JSON, EMQX |
| Integration | CPython C API, Qt |
| Build and configuration | Makefile, inih |

## System Architecture

```text
Sensors / Voice / Remote Commands
                |
                v
       Orange Pi Zero 2 Gateway
       +-----------------------+
       | control module list   |
       | pthread workers       |
       | POSIX message queue   |
       | alert coordinator     |
       +-----------------------+
          |              |
          v              v
  GPIO/OLED/Voice     MQTT / TCP
  Local Actuators     Cloud and Qt Client
```

## Design Highlights

### Pluggable device abstraction

Device capabilities are represented by a common `control` structure containing initialization, read, write, and cleanup callbacks. Modules are registered in a linked list so that new devices can be added without rewriting the main control flow.

### Producer-consumer event flow

Voice commands, sensor alarms, and network commands can arrive concurrently. POSIX message queues serialize these events before they reach shared actuators, reducing races between threads that would otherwise update GPIO and global device state directly.

### Alert pipeline

```text
Sensor sample
-> threshold/event evaluation
-> POSIX message queue
-> OLED + voice + buzzer
-> MQTT alarm publication
```

This creates a complete local-and-cloud alarm path instead of treating sensing, display, and reporting as unrelated tasks.

### Network communication

- Paho MQTT C publishes environment, alarm, and appliance-state JSON messages.
- A TCP long connection receives remote-control commands.
- `SO_KEEPALIVE` is configured to detect dead peers.
- Device and network settings are separated from code through INI files.

## Repository Layout

```text
.
├── smarthome/
│   ├── src/       # MQTT, sockets, devices, face integration, and OLED logic
│   ├── inc/       # Public headers and module interfaces
│   └── ini/       # GPIO and device configuration
└── testSmartHose/ # Qt desktop control client
```

## Getting Started

### Gateway prerequisites

- A Linux SBC with accessible GPIO interfaces
- wiringPi or a compatible board-specific GPIO library
- Paho MQTT C
- Python 3 development headers and libraries
- Drivers or libraries required by the connected OLED, voice module, and sensors

### Configuration

Update the following files for the target hardware and cloud environment:

- `smarthome/ini/gdevice.ini` for GPIO pins, buttons, and device modes
- `smarthome/inc/mqtt_client.h` for the broker, topics, and placeholder credentials
- Face-recognition scripts or environment variables for external API settings

Example credential injection:

```bash
export ALIBABA_CLOUD_ACCESS_KEY_ID="your-access-key-id"
export ALIBABA_CLOUD_ACCESS_KEY_SECRET="your-access-key-secret"
```

### Build and run

Build the gateway with the toolchain for the target Orange Pi image, then deploy the executable and INI files to the board. Runtime behavior can be checked through serial logs, the OLED, and MQTT messages.

For the desktop client, open `testSmartHose/testSmartHose.pro` in Qt Creator and enable the required Multimedia, Network, and SerialPort modules.

## Current Limitations

- Network reconnection and offline telemetry buffering can be strengthened.
- The TCP control channel should add authentication, authorization, and encrypted transport.
- Cloud credentials must not be hard-coded in source files or committed to a public repository.
- Product deployment should add watchdog supervision, structured logging, configuration validation, and long-duration stress testing.

## Project Scope

This repository is a portfolio and engineering-prototype project focused on Linux C development, modular device integration, multithreaded event handling, IoT communication, and edge-to-cloud system integration.
