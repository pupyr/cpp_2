#include "Timer.h"

void Timer::start() { m_start = Clock::now(); }
void Timer::stop() { m_end = Clock::now(); }
long long Timer::elapsed() {return std::chrono::duration_cast<std::chrono::microseconds>(m_end - m_start).count();}