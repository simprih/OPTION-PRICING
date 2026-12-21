#pragma once
#include "AsianOption.h"
#include <vector>
#include <stdexcept>

class AsianPutOption : public AsianOption
{
    private:
    double _strike;

    public:
    AsianPutOption(std::vector<double> timeSteps, double strike) : AsianOption(timeSteps), _strike(strike)
    {
        if(strike < 0) {throw std::invalid_argument("AsianPutOption: strike must be nonnegative");}
    }

    double payoff(double z) const override
    {
        if(z <= _strike)
        {
            return _strike - z;
        }
        return 0;
    }
};
