#include "EuropeanVanillaOption.h"
#include <stdexcept>  

EuropeanVanillaOption::EuropeanVanillaOption(double expiry, double strike) : Option(expiry), _strike(strike) 
{
    if(expiry < 0)
    {
        throw std::invalid_argument("expiry must be nonnegative");
    }
    if(strike < 0)
    {
        throw std::invalid_argument("strike must be nonnegative");
    }
}

double EuropeanVanillaOption::getStrike() const {return _strike;}

