# esp32-telemetry-node

Firmware for an ESP32-S3 telemetry node written in C using ESP-IDF v5.5.7 and FreeRTOS.

## Current Status

- FreeRTOS pipeline with `sensor_task` and `logger_task` communicating over a queue.
- Static ring buffer (`main/core/ring_buffer.c`) storing recent `telemetry_data_t` samples with overwrite-on-full behavior and moving average temperature logging.
- Currently tested on QEMU with simulated sensor readings. Hardware drivers (AHT20, BMP280, SSD1306) are next.

## Project Structure

```text
├── docs/                   # Component datasheets
├── main/
│   ├── core/
│   │   ├── ring_buffer.c   # Static circular buffer
│   │   └── ring_buffer.h
│   ├── board_pins.h        # Pin definitions
│   ├── CMakeLists.txt
│   └── main.c              # FreeRTOS tasks and entry point
└── CMakeLists.txt
```

## Build & Run

Requires ESP-IDF v5.5.7.

```bash
idf.py set-target esp32s3
idf.py build
```

Run on QEMU:

```bash
idf.py qemu monitor
```

Flash to hardware:

```bash
idf.py -p PORT flash monitor
```