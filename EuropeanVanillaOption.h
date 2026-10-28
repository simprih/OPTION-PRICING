# pragma once
# include "Option.h"

class EuropeanVanillaOption : public Option
{
    private:
    double _strike;

    public:
    EuropeanVanillaOption(double expiry, double strike);
};