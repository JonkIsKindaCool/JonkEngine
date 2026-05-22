#pragma once
#include "game/clocks/IClock.hpp"
#include <vector>

struct TimingPoint {
    double startTimeMs;
    double bpm;
    int    beatsPerMeasure;
    int    stepsPerBeat;

    double getMsPerBeat() const { return 60000.0 / bpm; }
    double getMsPerStep() const { return getMsPerBeat() / stepsPerBeat; }
};

class ControllableClock : public IClock {
    IClock&                  source;
    std::vector<TimingPoint> timingPoints;
    double                   rate        = 1.0;
    bool                     running     = true;
    double                   accumulated = 0.0;
    double                   lastSourceTime;

public:
    explicit ControllableClock(IClock& src);

    double getTime()   const override;
    double getBeat()   const override;
    double getStep()   const override;
    double getRate()   const override { return rate; }
    bool   isRunning() const override { return running; }

    void pause();
    void resume();
    void seek(double timeMs);
    void setRate(double r);
    void addTimingPoint(TimingPoint tp);

private:
    const TimingPoint& getCurrentTimingPoint() const;
};