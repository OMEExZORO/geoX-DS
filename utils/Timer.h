#ifndef TIMER_H
#define TIMER_H

#include <chrono>

class Timer {
    using Clock = std::chrono::high_resolution_clock;
    using TimePoint = std::chrono::time_point<Clock>;

    TimePoint t0, t1;
public:
    void start() { t0 = Clock::now(); }
    void stop()  { t1 = Clock::now(); }

    double elapsedMilliseconds() const {
        return std::chrono::duration<double, std::milli>(t1 - t0).count();
    }
    double elapsedMicroseconds() const {
        return std::chrono::duration<double, std::micro>(t1 - t0).count();
    }
};

#endif
