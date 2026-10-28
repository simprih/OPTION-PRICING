# pragma once
# include "Option.h"

enum class optionType{call, put};

class EuropeanVanillaOption : public Option
{
    private:
    double _strike;
    friend class BlackScholesPricer; // BlackScholesPricer can access to _strike

    public:
    EuropeanVanillaOption(double expiry, double strike);
    virtual optionType GetOptionType() const = 0;

    protected:
    double getStrike() const;
};