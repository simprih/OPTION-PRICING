#include "EuropeanDigitalCallOption.h"

EuropeanDigitalCallOption::EuropeanDigitalCallOption(double expiry, double strike) : EuropeanDigitalOption(expiry, strike) {}

double EuropeanDigitalCallOption::payoff(double z) const
{
    if(z >= getStrike()) {return 1;}
    return 0;
}

optionType EuropeanDigitalCallOption::GetOptionType() const {return optionType::call;}