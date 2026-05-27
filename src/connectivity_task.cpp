#include "connectivity_task.hpp"

ConnectivityTask::ConnectivityTask(EventQueue<Event>& queue, std::chrono::milliseconds period)
    : PeriodicTask("ConnectivityTask", period),
      queue_(queue),
      rng_(std::random_device{}()),
      toggle_chance_(0.0, 1.0) {}

void ConnectivityTask::execute() {
    maybe_toggle_states();

    Event event{};
    event.timestamp = std::chrono::steady_clock::now();
    event.source = name();

    if (event_index_ % 2 == 0) {
        event.type = EventType::BluetoothStatus;
        event.priority = EventPriority::Low;
        event.value = bluetooth_connected_ ? 1.0 : 0.0;
    } else {
        event.type = EventType::UsbStatus;
        event.priority = EventPriority::Low;
        event.value = usb_connected_ ? 1.0 : 0.0;
    }

    ++event_index_;
    queue_.push(event);
}

void ConnectivityTask::maybe_toggle_states() {
    if (toggle_chance_(rng_) < 0.15) {
        bluetooth_connected_ = !bluetooth_connected_;
    }

    if (toggle_chance_(rng_) < 0.10) {
        usb_connected_ = !usb_connected_;
    }
}