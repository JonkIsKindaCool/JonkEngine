#include "game/clocks/ControllableClock.hpp"
#include "game/utils/Logger.hpp"
#include <algorithm>
#include <stdexcept>

ControllableClock::ControllableClock(IClock &src)
    : source(src), lastSourceTime(src.getTime())
{
}

double ControllableClock::getTime() const
{
    if (!running)
        return accumulated;

    double delta = source.getTime() - lastSourceTime;
    return accumulated + delta * rate;
}

double ControllableClock::getBeat() const
{
    const TimingPoint &tp = getCurrentTimingPoint();
    double elapsed = getTime() - tp.startTimeMs;
    return elapsed / tp.getMsPerBeat();
}

double ControllableClock::getStep() const
{
    const TimingPoint &tp = getCurrentTimingPoint();
    double elapsed = getTime() - tp.startTimeMs;
    return elapsed / tp.getMsPerStep();
}

void ControllableClock::pause()
{
    if (!running)
        return;
    accumulated = getTime();
    running = false;
}

void ControllableClock::resume()
{
    if (running)
        return;
    lastSourceTime = source.getTime();
    running = true;
}

void ControllableClock::seek(double timeMs)
{
    accumulated = timeMs;
    lastSourceTime = source.getTime();
}

void ControllableClock::setRate(double r)
{
    accumulated = getTime();
    lastSourceTime = source.getTime();
    rate = r;
}

void ControllableClock::addTimingPoint(TimingPoint tp)
{
    timingPoints.push_back(tp);
    std::sort(timingPoints.begin(), timingPoints.end(),
              [](const TimingPoint &a, const TimingPoint &b)
              {
                  return a.startTimeMs < b.startTimeMs;
              });
}

const TimingPoint &ControllableClock::getCurrentTimingPoint() const
{
    if (timingPoints.empty())
        fatal("[ControllableClock] no timing points added");

    const TimingPoint *current = &timingPoints[0];
    for (const auto &tp : timingPoints)
    {
        if (tp.startTimeMs <= getTime())
            current = &tp;
        else
            break;
    }

    return *current;
}