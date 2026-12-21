#pragma once
#include "Option.h"

class EuropeanVanillaOption : public Option
{
    private:
    double _strike;
    friend class BlackScholesPricer; // BlackScholesPricer can access to _strike

    public:
    enum class optionType{call, put};
    EuropeanVanillaOption(double expiry, double strike);
    virtual optionType GetOptionType() const = 0;

    protected:
    double getStrike() const;
};

using optionType = EuropeanVanillaOption::optionType; // both spellings work
