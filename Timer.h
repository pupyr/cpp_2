#include <chrono>

class Timer {
public:
    using Clock = std::chrono::steady_clock;
    using TimePoint = Clock::time_point;

    void start();
    void stop();

    long long elapsed();

private:
    TimePoint m_start;
    TimePoint m_end;
};