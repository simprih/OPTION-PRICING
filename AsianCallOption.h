#pragma once
#include "AsianOption.h"
#include <vector>
#include <stdexcept>

class AsianCallOption : public AsianOption
{
    private:
    double _strike;

    public:
    AsianCallOption(std::vector<double> timeSteps, double strike) : AsianOption(timeSteps), _strike(strike)
    {
        if(strike < 0) {throw std::invalid_argument("AsianCallOption: strike must be nonnegative");}
    }

    double payoff(double z) const override
    {
        if(z >= _strike)
        {
            return z - _strike;
        }
        return 0;
    }
};
