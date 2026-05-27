#ifndef SYSTEM_STATE_STORE_HPP
#define SYSTEM_STATE_STORE_HPP

#include "types.hpp"

#include <mutex>

class SystemStateStore {
public:
    void update_from_event(const Event& event) {
        std::lock_guard<std::mutex> lock(mutex_);

        switch (event.type) {
            case EventType::Speed:
                state_.speed = event.value;
                break;
            case EventType::BatteryLevel:
                state_.battery_level = event.value;
                break;
            case EventType::Temperature:
                state_.temperature = event.value;
                break;
            case EventType::ObstacleDistance:
                state_.obstacle_distance = event.value;
                break;
            case EventType::BluetoothStatus:
                state_.bluetooth_connected = (event.value >= 0.5);
                break;
            case EventType::UsbStatus:
                state_.usb_connected = (event.value >= 0.5);
                break;
        }
    }

    SystemState snapshot() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return state_;
    }

private:
    mutable std::mutex mutex_;
    SystemState state_;
};

#endif