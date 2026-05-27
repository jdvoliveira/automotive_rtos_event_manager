#include "alert_manager.hpp"
#include "connectivity_task.hpp"
#include "event_queue.hpp"
#include "runtime_metrics.hpp"
#include "sensor_task.hpp"
#include "system_state_store.hpp"
#include "types.hpp"

#include <chrono>
#include <iostream>

namespace {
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
} // namespace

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
                << " priority=" << to_string(event.priority)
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