#ifndef SENSOR_TASK_HPP
#define SENSOR_TASK_HPP

#include "event_queue.hpp"
#include "task.hpp"
#include "types.hpp"

#include <chrono>
#include <random>

class SensorTask : public PeriodicTask {
public:
    SensorTask(EventQueue<Event>& queue, std::chrono::milliseconds period);

protected:
    void execute() override;

private:
    void update_signals();
    static double clamp(double value, double min_value, double max_value);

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

#endif