#pragma once
#include "EuropeanDigitalOption.h"

class EuropeanDigitalCallOption : public EuropeanDigitalOption
{
public:
	EuropeanDigitalCallOption(double expiry, double strike) : EuropeanDigitalOption(expiry, strike)
	{
	}

	optionType GetOptionType() override
	{
		return optionType::call;
	}

	// h(z) = 1 si z >= K, 0 sinon
	double payoff(double cours) override
	{
		if (cours >= getStrike())
		{
			return 1.0;
		}
		return 0.0;
	}
};
