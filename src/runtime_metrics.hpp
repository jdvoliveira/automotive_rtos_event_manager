#ifndef RUNTIME_METRICS_HPP
#define RUNTIME_METRICS_HPP

#include "types.hpp"

#include <algorithm>
#include <cstddef>
#include <iostream>

struct RuntimeMetrics {
    std::size_t processed_events{0};

    std::size_t speed_events{0};
    std::size_t battery_events{0};
    std::size_t temperature_events{0};
    std::size_t obstacle_events{0};
    std::size_t bluetooth_events{0};
    std::size_t usb_events{0};

    std::size_t info_alerts{0};
    std::size_t warning_alerts{0};
    std::size_t critical_alerts{0};

    long long total_latency_us{0};
    long long max_latency_us{0};

    void record_event(const Event& event, long long latency_us) {
        ++processed_events;
        total_latency_us += latency_us;
        max_latency_us = std::max(max_latency_us, latency_us);

        switch (event.type) {
            case EventType::Speed:
                ++speed_events;
                break;
            case EventType::BatteryLevel:
                ++battery_events;
                break;
            case EventType::Temperature:
                ++temperature_events;
                break;
            case EventType::ObstacleDistance:
                ++obstacle_events;
                break;
            case EventType::BluetoothStatus:
                ++bluetooth_events;
                break;
            case EventType::UsbStatus:
                ++usb_events;
                break;
        }
    }

    void record_alert(const Alert& alert) {
        switch (alert.severity) {
            case AlertSeverity::Info:
                ++info_alerts;
                break;
            case AlertSeverity::Warning:
                ++warning_alerts;
                break;
            case AlertSeverity::Critical:
                ++critical_alerts;
                break;
        }
    }

    double average_latency_us() const {
        if (processed_events == 0) {
            return 0.0;
        }
        return static_cast<double>(total_latency_us) / static_cast<double>(processed_events);
    }

    void print_summary() const {
        std::cout << "\n=== Runtime Metrics ===\n";
        std::cout << "Processed events: " << processed_events << "\n";
        std::cout << "Average latency: " << average_latency_us() << " us\n";
        std::cout << "Max latency: " << max_latency_us << " us\n";

        std::cout << "\nEvent counts by type:\n";
        std::cout << "  Speed: " << speed_events << "\n";
        std::cout << "  BatteryLevel: " << battery_events << "\n";
        std::cout << "  Temperature: " << temperature_events << "\n";
        std::cout << "  ObstacleDistance: " << obstacle_events << "\n";
        std::cout << "  BluetoothStatus: " << bluetooth_events << "\n";
        std::cout << "  UsbStatus: " << usb_events << "\n";

        std::cout << "\nAlert counts by severity:\n";
        std::cout << "  Info: " << info_alerts << "\n";
        std::cout << "  Warning: " << warning_alerts << "\n";
        std::cout << "  Critical: " << critical_alerts << "\n";
    }
};

#endif