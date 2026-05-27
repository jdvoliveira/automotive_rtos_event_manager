#ifndef ALERT_MANAGER_HPP
#define ALERT_MANAGER_HPP

#include "types.hpp"

#include <vector>

class AlertManager {
public:
    std::vector<Alert> evaluate(const Event& event, const SystemState& state) const {
        std::vector<Alert> alerts;

        switch (event.type) {
            case EventType::BatteryLevel:
                if (state.battery_level < 10.0) {
                    alerts.push_back(make_alert(AlertSeverity::Critical, "Battery level critical"));
                } else if (state.battery_level < 20.0) {
                    alerts.push_back(make_alert(AlertSeverity::Warning, "Battery level low"));
                }
                break;

            case EventType::Temperature:
                if (state.temperature > 105.0) {
                    alerts.push_back(make_alert(AlertSeverity::Critical, "Temperature critical"));
                } else if (state.temperature > 90.0) {
                    alerts.push_back(make_alert(AlertSeverity::Warning, "Temperature high"));
                }
                break;

            case EventType::ObstacleDistance:
                if (state.obstacle_distance < 10.0) {
                    alerts.push_back(make_alert(AlertSeverity::Critical, "Obstacle too close"));
                }
                break;

            case EventType::BluetoothStatus:
                if (!state.bluetooth_connected) {
                    alerts.push_back(make_alert(AlertSeverity::Info, "Bluetooth disconnected"));
                }
                break;

            case EventType::UsbStatus:
                if (!state.usb_connected) {
                    alerts.push_back(make_alert(AlertSeverity::Info, "USB disconnected"));
                }
                break;

            case EventType::Speed:
            default:
                break;
        }

        return alerts;
    }

private:
    Alert make_alert(AlertSeverity severity, const std::string& message) const {
        return Alert{
            severity,
            message,
            std::chrono::steady_clock::now()
        };
    }
};

#endif