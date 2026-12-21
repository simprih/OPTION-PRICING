#include "AmericanPutOption.h"

AmericanPutOption::AmericanPutOption(double expiry, double strike) : AmericanOption(expiry, strike) {}

double AmericanPutOption::payoff(double z) const
{
    double K = getStrike();
    if(z <= K)
    {
        return K - z;
    }
    return 0;
}