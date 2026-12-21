#include "EuropeanDigitalPutOption.h"

EuropeanDigitalPutOption::EuropeanDigitalPutOption(double expiry, double strike) : EuropeanDigitalOption(expiry, strike) {}

double EuropeanDigitalPutOption::payoff(double z) const
{
    if(z <= getStrike()) {return 1;}
    return 0;
}

optionType EuropeanDigitalPutOption::GetOptionType() const {return optionType::put;}