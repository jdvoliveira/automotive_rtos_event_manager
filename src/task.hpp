#ifndef TASK_HPP
#define TASK_HPP

#include <atomic>
#include <chrono>
#include <iostream>
#include <string>
#include <thread>

class PeriodicTask {
public:
    PeriodicTask(std::string name, std::chrono::milliseconds period)
        : name_(std::move(name)), period_(period) {}

    virtual ~PeriodicTask() {
        stop();
    }

    void start() {
        if (running_) {
            return;
        }

        running_ = true;
        thread_ = std::thread([this]() {
            run_loop();
        });
    }

    void stop() {
        running_ = false;
        if (thread_.joinable()) {
            thread_.join();
        }
    }

    const std::string& name() const {
        return name_;
    }

    std::size_t execution_count() const {
        return execution_count_;
    }

    std::size_t deadline_miss_count() const {
        return deadline_miss_count_;
    }

protected:
    virtual void execute() = 0;

private:
    void run_loop() {
        while (running_) {
            const auto cycle_start = std::chrono::steady_clock::now();

            execute();
            ++execution_count_;

            const auto cycle_end = std::chrono::steady_clock::now();
            const auto elapsed =
                std::chrono::duration_cast<std::chrono::milliseconds>(cycle_end - cycle_start);

            if (elapsed > period_) {
                ++deadline_miss_count_;
                std::cout << "[Scheduler] Deadline miss in " << name_
                          << " execution=" << elapsed.count()
                          << "ms period=" << period_.count() << "ms\n";
                continue;
            }

            const auto sleep_time = period_ - elapsed;
            std::this_thread::sleep_for(sleep_time);
        }
    }

    std::string name_;
    std::chrono::milliseconds period_;
    std::atomic<bool> running_{false};
    std::thread thread_;
    std::atomic<std::size_t> execution_count_{0};
    std::atomic<std::size_t> deadline_miss_count_{0};
};

#endif