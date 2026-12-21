#pragma once
#include "Option.h"
#include <vector>
#include <stdexcept>

class AsianOption : public Option
{
    private:
    std::vector<double> _timeSteps;

    // Check the dates and return the last one (the expiry)
    static double lastDate(const std::vector<double>& timeSteps)
    {
        if(timeSteps.empty()) {throw std::invalid_argument("AsianOption: at least one date is needed");}
        for (std::size_t k = 0; k < timeSteps.size(); k++)
        {
            if(timeSteps[k] < 0) {throw std::invalid_argument("AsianOption: dates must be nonnegative");}
            if(k > 0 && timeSteps[k] <= timeSteps[k-1]) {throw std::invalid_argument("AsianOption: dates must be strictly increasing");}
        }
        return timeSteps.back();
    }

    public:
    AsianOption(std::vector<double> timeSteps) : Option(lastDate(timeSteps)), _timeSteps(timeSteps) {}

    std::vector<double> getTimeSteps() const {return _timeSteps;}

    // Payoff of the average price
    double payoffPath(const std::vector<double>& v) const override final
    {
        if(v.empty()) {throw std::invalid_argument("AsianOption: the path is empty");}
        double sum = 0;
        for (std::size_t i = 0; i < v.size(); i++) {sum += v[i];}
        return payoff(sum / v.size());
    }

    bool isAsianOption() const override {return true;}
};
