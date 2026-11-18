#pragma once
#include "EuropeanVanillaOption.h"
class PutOption : public EuropeanVanillaOption
{
public:
	using EuropeanVanillaOption::EuropeanVanillaOption;
	optionType GetOptionType() override
	{
		return optionType::put;
	}
	double payoff(double cours) override
	{
		if (getStrike() - cours >= 0)
		{
			return getStrike() - cours;
		}
		return 0;
	}

};

