#pragma once
#include "EuropeanVanillaOption.h"

class BlackScholesPricer
{
private:
	EuropeanVanillaOption* option;
	double asset_price;
	double interest_rate;
	double volatility;

public : 
	BlackScholesPricer(EuropeanVanillaOption* option, double asset_price, double interest_rate, double volatility)
	{
		this->option = option;
		this->asset_price = asset_price;
		this->interest_rate = interest_rate;
		this->volatility = volatility;
	}
	double operator()() const;
	double delta() const;
};

