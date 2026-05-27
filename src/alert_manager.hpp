#ifndef ALERT_MANAGER_HPP
#define ALERT_MANAGER_HPP

#include "types.hpp"

#include <vector>

class AlertManager {
public:
    std::vector<Alert> evaluate(const Event& event, const SystemState& state) {
        std::vector<Alert> alerts;

        switch (event.type) {
            case EventType::BatteryLevel:
                handle_battery(state, alerts);
                break;

            case EventType::Temperature:
                handle_temperature(state, alerts);
                break;

            case EventType::ObstacleDistance:
                handle_obstacle(state, alerts);
                break;

            case EventType::BluetoothStatus:
                handle_bluetooth(state, alerts);
                break;

            case EventType::UsbStatus:
                handle_usb(state, alerts);
                break;

            case EventType::Speed:
            default:
                break;
        }

        return alerts;
    }

private:
    void handle_battery(const SystemState& state, std::vector<Alert>& alerts) {
        if (state.battery_level < 10.0) {
            if (!battery_critical_active_) {
                alerts.push_back(make_alert(AlertSeverity::Critical, "Battery level critical"));
                battery_critical_active_ = true;
            }
            battery_warning_active_ = false;
        } else if (state.battery_level < 20.0) {
            battery_critical_active_ = false;
            if (!battery_warning_active_) {
                alerts.push_back(make_alert(AlertSeverity::Warning, "Battery level low"));
                battery_warning_active_ = true;
            }
        } else {
            battery_warning_active_ = false;
            battery_critical_active_ = false;
        }
    }

    void handle_temperature(const SystemState& state, std::vector<Alert>& alerts) {
        if (state.temperature > 105.0) {
            if (!temperature_critical_active_) {
                alerts.push_back(make_alert(AlertSeverity::Critical, "Temperature critical"));
                temperature_critical_active_ = true;
            }
            temperature_warning_active_ = false;
        } else if (state.temperature > 90.0) {
            temperature_critical_active_ = false;
            if (!temperature_warning_active_) {
                alerts.push_back(make_alert(AlertSeverity::Warning, "Temperature high"));
                temperature_warning_active_ = true;
            }
        } else {
            temperature_warning_active_ = false;
            temperature_critical_active_ = false;
        }
    }

    void handle_obstacle(const SystemState& state, std::vector<Alert>& alerts) {
        if (state.obstacle_distance < 10.0) {
            if (!obstacle_critical_active_) {
                alerts.push_back(make_alert(AlertSeverity::Critical, "Obstacle too close"));
                obstacle_critical_active_ = true;
            }
        } else {
            obstacle_critical_active_ = false;
        }
    }

    void handle_bluetooth(const SystemState& state, std::vector<Alert>& alerts) {
        if (!state.bluetooth_connected) {
            if (!bluetooth_disconnected_active_) {
                alerts.push_back(make_alert(AlertSeverity::Info, "Bluetooth disconnected"));
                bluetooth_disconnected_active_ = true;
            }
        } else {
            bluetooth_disconnected_active_ = false;
        }
    }

    void handle_usb(const SystemState& state, std::vector<Alert>& alerts) {
        if (!state.usb_connected) {
            if (!usb_disconnected_active_) {
                alerts.push_back(make_alert(AlertSeverity::Info, "USB disconnected"));
                usb_disconnected_active_ = true;
            }
        } else {
            usb_disconnected_active_ = false;
        }
    }

    Alert make_alert(AlertSeverity severity, const std::string& message) const {
        return Alert{
            severity,
            message,
            std::chrono::steady_clock::now()
        };
    }

    bool battery_warning_active_{false};
    bool battery_critical_active_{false};

    bool temperature_warning_active_{false};
    bool temperature_critical_active_{false};

    bool obstacle_critical_active_{false};

    bool bluetooth_disconnected_active_{false};
    bool usb_disconnected_active_{false};
};

#endif