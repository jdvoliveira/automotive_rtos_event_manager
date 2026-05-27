#ifndef TYPES_HPP
#define TYPES_HPP

#include <chrono>
#include <string>

enum class EventType {
    Speed,
    BatteryLevel,
    Temperature,
    ObstacleDistance,
    BluetoothStatus,
    UsbStatus
};

inline std::string to_string(EventType type) {
    switch (type) {
        case EventType::Speed: return "Speed";
        case EventType::BatteryLevel: return "BatteryLevel";
        case EventType::Temperature: return "Temperature";
        case EventType::ObstacleDistance: return "ObstacleDistance";
        case EventType::BluetoothStatus: return "BluetoothStatus";
        case EventType::UsbStatus: return "UsbStatus";
        default: return "Unknown";
    }
}

struct Event {
    EventType type;
    double value;
    std::chrono::steady_clock::time_point timestamp;
    std::string source;
};

#endif