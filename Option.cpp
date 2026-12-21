#include "Option.h"
#include <stdexcept>

Option::Option(double expiry) : _expiry(expiry) {}

double Option::getExpiry() const {return _expiry;}

double Option::payoffPath(const std::vector<double>& v) const
{
    if(v.empty()) 
    {
        throw std::invalid_argument("Option: the path is empty");
    }
    return payoff(v.back());
}
bool Option::isAsianOption() const {return false;}
bool Option::isAmericanOption() const {return false;}
