#include "event_queue.hpp"
#include "task.hpp"
#include "types.hpp"

#include <chrono>
#include <iostream>
#include <random>
#include <thread>

class SensorTask : public PeriodicTask {
public:
    SensorTask(EventQueue<Event>& queue, std::chrono::milliseconds period)
        : PeriodicTask("SensorTask", period),
          queue_(queue),
          rng_(std::random_device{}()),
          speed_dist_(0.0, 135.0),
          battery_dist_(10.0, 100.0),
          temperature_dist_(20.0, 120.0),
          obstacle_dist_(1.0, 100.0) {}

protected:
    void execute() override {
        Event event{};
        event.timestamp = std::chrono::steady_clock::now();
        event.source = name();

        switch (event_index_ % 4) {
            case 0:
                event.type = EventType::Speed;
                event.value = speed_dist_(rng_);
                break;
            case 1:
                event.type = EventType::BatteryLevel;
                event.value = battery_dist_(rng_);
                break;
            case 2:
                event.type = EventType::Temperature;
                event.value = temperature_dist_(rng_);
                break;
            case 3:
            default:
                event.type = EventType::ObstacleDistance;
                event.value = obstacle_dist_(rng_);
                break;
        }

        ++event_index_;
        queue_.push(event);
    }

private:
    EventQueue<Event>& queue_;
    std::mt19937 rng_;
    std::uniform_real_distribution<double> speed_dist_;
    std::uniform_real_distribution<double> battery_dist_;
    std::uniform_real_distribution<double> temperature_dist_;
    std::uniform_real_distribution<double> obstacle_dist_;
    std::size_t event_index_{0};
};

int main() {
    EventQueue<Event> event_queue;

    SensorTask sensor_task(event_queue, std::chrono::milliseconds(100));
    sensor_task.start();

    const auto demo_start = std::chrono::steady_clock::now();
    const auto demo_duration = std::chrono::seconds(10);

    std::size_t processed_events = 0;

    while (std::chrono::steady_clock::now() - demo_start < demo_duration) {
        Event event = event_queue.wait_and_pop();

        const auto now = std::chrono::steady_clock::now();
        const auto latency =
            std::chrono::duration_cast<std::chrono::milliseconds>(now - event.timestamp);

        std::cout << "[EVENT] source=" << event.source
                  << " type=" << to_string(event.type)
                  << " value=" << event.value
                  << " latency=" << latency.count() << "ms\n";

        ++processed_events;
    }

    sensor_task.stop();

    std::cout << "\n=== Final Stats ===\n";
    std::cout << "Processed events: " << processed_events << "\n";
    std::cout << "SensorTask executions: " << sensor_task.execution_count() << "\n";
    std::cout << "SensorTask deadline misses: " << sensor_task.deadline_miss_count() << "\n";

    return 0;
}