# Automotive RTOS Event Manager

A C++ prototype for simulating an automotive real-time event-processing backend with periodic tasks, inter-task communication, state aggregation, alert handling, and runtime timing metrics.

## Overview

This project models a simplified automotive embedded backend inspired by RTOS-style execution patterns. It focuses on how periodic tasks can generate telemetry and connectivity events, how these events can be processed through a shared event queue, and how a central manager can maintain system state and trigger alerts based on signal thresholds.

The prototype is designed as a lightweight demonstrator for:
- periodic task scheduling
- thread-safe event passing
- telemetry and connectivity event handling
- state aggregation
- alert generation with deduplication
- runtime latency monitoring
- event criticality classification

## Features

- **Periodic task model**
  - `SensorTask` running at 100 ms
  - `ConnectivityTask` running at 500 ms

- **Automotive-style signals**
  - speed
  - battery level
  - temperature
  - obstacle distance
  - Bluetooth connection state
  - USB connection state

- **Thread-safe event queue**
  - producer-consumer communication between tasks and the event manager

- **System state aggregation**
  - latest vehicle and connectivity state stored in a central `SystemStateStore`

- **Alert handling**
  - low-level connectivity alerts
  - critical obstacle alerts
  - deduplicated alert generation on state transitions

- **Runtime metrics**
  - processed event counts
  - event counts by type
  - average and maximum processing latency
  - deadline miss counters per periodic task

- **Event priority classification**
  - `Low`
  - `Normal`
  - `High`

## Architecture

### Main components

- **SensorTask**
  - simulates vehicle-related telemetry
  - generates periodic events for speed, battery, temperature, and obstacle distance

- **ConnectivityTask**
  - simulates Bluetooth and USB connection state updates

- **EventQueue**
  - thread-safe queue used for inter-task communication

- **SystemStateStore**
  - stores the latest system snapshot derived from incoming events

- **AlertManager**
  - evaluates updated system state
  - emits alerts when thresholds or state transitions are detected
  - avoids repeated alert spam while a condition remains active

- **RuntimeMetrics**
  - records latency and event/alert counters for observability

## Event processing flow

1. A periodic task generates a new event
2. The event is pushed into the shared queue
3. The main event-processing loop pops the event
4. The system state is updated
5. Alerts are evaluated from the new state
6. Runtime metrics are updated
7. Event, state, and alert information are logged

## Example alert rules

- **ObstacleDistance < 10** → `Critical`
- **Bluetooth disconnected** → `Info`
- **USB disconnected** → `Info`

The implementation is intentionally lightweight and focused on demonstrating architecture and runtime behavior rather than hardware-specific deployment.

## Build

```bash
mkdir -p build
cd build
cmake ..
make
./automotive_rtos_event_manager
```

## Example output

```text
[EVENT] source=SensorTask type=ObstacleDistance priority=High value=7.63 latency=13us
[ALERT] severity=Critical message="Obstacle too close"
[STATE] speed=90.34 battery=95.1 temp=83.40 obstacle=7.63 bt=1 usb=1
```

## Current scope

This repository is a simulation-oriented prototype and does not target a specific hardware board or RTOS kernel in its current version. The implementation uses standard C++ concurrency primitives to model RTOS-inspired behavior in a desktop environment.

## Why this project

I built this project to complement my Android Automotive OS work by exploring the embedded real-time side of automotive software stacks. It represents the backend/event-processing perspective that can later be integrated with an HMI-facing automotive application layer.

## Future work

- replace the simulated scheduler with a FreeRTOS-based implementation
- introduce priority-aware dispatching policies
- add configurable signal scenarios
- export runtime metrics to file
- connect this backend simulation to an Android Automotive HMI prototype
- build a larger end-to-end automotive software demonstrator combining embedded event management and infotainment-facing visualization

## Related project

This project is intended to complement my Android Automotive prototype:

- **AAOS Vehicle Monitor** – HMI/dashboard-oriented automotive prototype built with Kotlin for Android Automotive OS

Together, both repositories cover:
- infotainment/HMI-side prototyping
- real-time/backend event processing concepts
- a broader automotive software architecture perspective