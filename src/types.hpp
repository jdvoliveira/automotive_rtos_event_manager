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

enum class EventPriority {
    Low,
    Normal,
    High
};

inline std::string to_string(EventPriority priority) {
    switch (priority) {
        case EventPriority::Low: return "Low";
        case EventPriority::Normal: return "Normal";
        case EventPriority::High: return "High";
        default: return "Unknown";
    }
}

enum class AlertSeverity {
    Info,
    Warning,
    Critical
};

inline std::string to_string(AlertSeverity severity) {
    switch (severity) {
        case AlertSeverity::Info: return "Info";
        case AlertSeverity::Warning: return "Warning";
        case AlertSeverity::Critical: return "Critical";
        default: return "Unknown";
    }
}

struct Event {
    EventType type;
    EventPriority priority;
    double value;
    std::chrono::steady_clock::time_point timestamp;
    std::string source;
};

struct Alert {
    AlertSeverity severity;
    std::string message;
    std::chrono::steady_clock::time_point timestamp;
};

struct SystemState {
    double speed{0.0};
    double battery_level{100.0};
    double temperature{25.0};
    double obstacle_distance{100.0};
    bool bluetooth_connected{false};
    bool usb_connected{false};
};

#endif