#include "sensor_task.hpp"

#include <algorithm>

SensorTask::SensorTask(EventQueue<Event>& queue, std::chrono::milliseconds period)
    : PeriodicTask("SensorTask", period),
      queue_(queue),
      rng_(std::random_device{}()),
      delta_speed_dist_(-8.0, 8.0),
      delta_temp_noise_dist_(-1.5, 1.5),
      delta_obstacle_dist_(-6.0, 6.0),
      critical_obstacle_chance_(0.0, 1.0) {}

void SensorTask::execute() {
    update_signals();

    Event event{};
    event.timestamp = std::chrono::steady_clock::now();
    event.source = name();

    switch (event_index_ % 4) {
        case 0:
            event.type = EventType::Speed;
            event.priority = EventPriority::Normal;
            event.value = current_speed_;
            break;
        case 1:
            event.type = EventType::BatteryLevel;
            event.priority = EventPriority::Normal;
            event.value = current_battery_;
            break;
        case 2:
            event.type = EventType::Temperature;
            event.priority = EventPriority::High;
            event.value = current_temperature_;
            break;
        case 3:
        default:
            event.type = EventType::ObstacleDistance;
            event.priority = EventPriority::High;
            event.value = current_obstacle_distance_;
            break;
    }

    ++event_index_;
    queue_.push(event);
}

void SensorTask::update_signals() {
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

double SensorTask::clamp(double value, double min_value, double max_value) {
    return std::max(min_value, std::min(value, max_value));
}