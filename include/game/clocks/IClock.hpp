#pragma once
#include <cstdint>

class IClock {
public:
    virtual ~IClock() = default;

    virtual double getTime()    const = 0; 
    virtual double getBeat()    const = 0;
    virtual double getStep()    const = 0;
    virtual double getRate()    const = 0;
    virtual bool   isRunning()  const = 0;
};