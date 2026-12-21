#pragma once
#include "EuropeanVanillaOption.h"
#include "EuropeanDigitalOption.h"

class BlackScholesPricer
{
    private:
    EuropeanVanillaOption* _option = nullptr;
    EuropeanDigitalOption* _digital = nullptr; // used only for digital options
    double digitalPrice() const;
    double digitalDelta() const;
    double _asset_price, _interest_rate, _volatility;

    public:
    BlackScholesPricer (EuropeanVanillaOption* option, double asset_price, double interest_rate, double volatility);
    BlackScholesPricer (EuropeanDigitalOption* option, double asset_price, double interest_rate, double volatility);

    double operator()() const ;
    double delta() const;
};