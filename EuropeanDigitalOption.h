#pragma once
#include "Option.h"
#include "EuropeanVanillaOption.h" // for optionType

class EuropeanDigitalOption : public Option
{
    private:
    double _strike;
    friend class BlackScholesPricer; // BlackScholesPricer can access to _strike

    public:
    EuropeanDigitalOption(double expiry, double strike);
    virtual optionType GetOptionType() const = 0;

    protected:
    double getStrike() const;
};