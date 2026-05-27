#ifndef CONNECTIVITY_TASK_HPP
#define CONNECTIVITY_TASK_HPP

#include "event_queue.hpp"
#include "task.hpp"
#include "types.hpp"

#include <chrono>
#include <random>

class ConnectivityTask : public PeriodicTask {
public:
    ConnectivityTask(EventQueue<Event>& queue, std::chrono::milliseconds period);

protected:
    void execute() override;

private:
    void maybe_toggle_states();

    EventQueue<Event>& queue_;
    std::mt19937 rng_;
    std::uniform_real_distribution<double> toggle_chance_;

    bool bluetooth_connected_{true};
    bool usb_connected_{false};

    std::size_t event_index_{0};
};

#endif