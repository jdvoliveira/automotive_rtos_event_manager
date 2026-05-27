#include "alert_manager.hpp"
#include "event_queue.hpp"
#include "system_state_store.hpp"
#include "task.hpp"
#include "types.hpp"

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <iostream>
#include <random>
#include <thread>

namespace {
double clamp(double value, double min_value, double max_value) {
    return std::max(min_value, std::min(value, max_value));
}

void print_state(const SystemState& state) {
    std::cout << "[STATE] "
              << "speed=" << state.speed
              << " battery=" << state.battery_level
              << " temp=" << state.temperature
              << " obstacle=" << state.obstacle_distance
              << " bt=" << (state.bluetooth_connected ? 1 : 0)
              << " usb=" << (state.usb_connected ? 1 : 0)
              << "\n";
}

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
} // namespace

class SensorTask : public PeriodicTask {
public:
    SensorTask(EventQueue<Event>& queue, std::chrono::milliseconds period)
        : PeriodicTask("SensorTask", period),
          queue_(queue),
          rng_(std::random_device{}()),
          delta_speed_dist_(-8.0, 8.0),
          delta_temp_noise_dist_(-1.5, 1.5),
          delta_obstacle_dist_(-6.0, 6.0),
          critical_obstacle_chance_(0.0, 1.0) {}

protected:
    void execute() override {
        update_signals();

        Event event{};
        event.timestamp = std::chrono::steady_clock::now();
        event.source = name();

        switch (event_index_ % 4) {
            case 0:
                event.type = EventType::Speed;
                event.value = current_speed_;
                break;
            case 1:
                event.type = EventType::BatteryLevel;
                event.value = current_battery_;
                break;
            case 2:
                event.type = EventType::Temperature;
                event.value = current_temperature_;
                break;
            case 3:
            default:
                event.type = EventType::ObstacleDistance;
                event.value = current_obstacle_distance_;
                break;
        }

        ++event_index_;
        queue_.push(event);
    }

private:
    void update_signals() {
        // Speed changes gradually
        current_speed_ += delta_speed_dist_(rng_);
        current_speed_ = clamp(current_speed_, 0.0, 130.0);

        // Battery drains slowly
        current_battery_ -= 0.05;
        current_battery_ = clamp(current_battery_, 0.0, 100.0);

        // Temperature changes based on speed
        const double target_temperature = 35.0 + (current_speed_ / 130.0) * 75.0;
        current_temperature_ += (target_temperature - current_temperature_) * 0.12;
        current_temperature_ += delta_temp_noise_dist_(rng_);
        current_temperature_ = clamp(current_temperature_, 20.0, 120.0);

        // Obstacle distance changes randomly
        current_obstacle_distance_ += delta_obstacle_dist_(rng_);

        // Occasionally simulate a dangerous close obstacle
        if (critical_obstacle_chance_(rng_) < 0.05) {
            current_obstacle_distance_ = 3.0 + critical_obstacle_chance_(rng_) * 5.0;
        }

        current_obstacle_distance_ = clamp(current_obstacle_distance_, 1.0, 100.0);
    }

    EventQueue<Event>& queue_;
    std::mt19937 rng_;

    std::uniform_real_distribution<double> delta_speed_dist_;
    std::uniform_real_distribution<double> delta_temp_noise_dist_;
    std::uniform_real_distribution<double> delta_obstacle_dist_;
    std::uniform_real_distribution<double> critical_obstacle_chance_;

    double current_speed_{50.0};
    double current_battery_{100.0};
    double current_temperature_{45.0};
    double current_obstacle_distance_{40.0};

    std::size_t event_index_{0};
};

class ConnectivityTask : public PeriodicTask {
public:
    ConnectivityTask(EventQueue<Event>& queue, std::chrono::milliseconds period)
        : PeriodicTask("ConnectivityTask", period),
          queue_(queue),
          rng_(std::random_device{}()),
          toggle_chance_(0.0, 1.0) {}

protected:
    void execute() override {
        maybe_toggle_states();

        Event event{};
        event.timestamp = std::chrono::steady_clock::now();
        event.source = name();

        if (event_index_ % 2 == 0) {
            event.type = EventType::BluetoothStatus;
            event.value = bluetooth_connected_ ? 1.0 : 0.0;
        } else {
            event.type = EventType::UsbStatus;
            event.value = usb_connected_ ? 1.0 : 0.0;
        }

        ++event_index_;
        queue_.push(event);
    }

private:
    void maybe_toggle_states() {
        if (toggle_chance_(rng_) < 0.15) {
            bluetooth_connected_ = !bluetooth_connected_;
        }

        if (toggle_chance_(rng_) < 0.10) {
            usb_connected_ = !usb_connected_;
        }
    }

    EventQueue<Event>& queue_;
    std::mt19937 rng_;
    std::uniform_real_distribution<double> toggle_chance_;

    bool bluetooth_connected_{true};
    bool usb_connected_{false};

    std::size_t event_index_{0};
};

int main() {
    EventQueue<Event> event_queue;
    SystemStateStore state_store;
    AlertManager alert_manager;
    RuntimeMetrics metrics;

    SensorTask sensor_task(event_queue, std::chrono::milliseconds(100));
    ConnectivityTask connectivity_task(event_queue, std::chrono::milliseconds(500));

    sensor_task.start();
    connectivity_task.start();

    const auto demo_start = std::chrono::steady_clock::now();
    const auto demo_duration = std::chrono::seconds(10);

    std::size_t state_print_counter = 0;

    while (std::chrono::steady_clock::now() - demo_start < demo_duration) {
        Event event = event_queue.wait_and_pop();

        const auto now = std::chrono::steady_clock::now();
        const auto latency_us =
            std::chrono::duration_cast<std::chrono::microseconds>(now - event.timestamp).count();

        state_store.update_from_event(event);
        SystemState current_state = state_store.snapshot();

        metrics.record_event(event, latency_us);

        std::cout << "[EVENT] source=" << event.source
                  << " type=" << to_string(event.type)
                  << " value=" << event.value
                  << " latency=" << latency_us << "us\n";

        const auto alerts = alert_manager.evaluate(event, current_state);
        for (const auto& alert : alerts) {
            metrics.record_alert(alert);
            std::cout << "[ALERT] severity=" << to_string(alert.severity)
                      << " message=\"" << alert.message << "\"\n";
        }

        if (++state_print_counter % 5 == 0) {
            print_state(current_state);
        }
    }

    sensor_task.stop();
    connectivity_task.stop();

    std::cout << "\n=== Task Stats ===\n";
    std::cout << "SensorTask executions: " << sensor_task.execution_count() << "\n";
    std::cout << "SensorTask deadline misses: " << sensor_task.deadline_miss_count() << "\n";
    std::cout << "ConnectivityTask executions: " << connectivity_task.execution_count() << "\n";
    std::cout << "ConnectivityTask deadline misses: " << connectivity_task.deadline_miss_count() << "\n";

    metrics.print_summary();

    return 0;
}