#pragma once
#include "EuropeanVanillaOption.h"

class CallOption : public EuropeanVanillaOption
{
public:
	using EuropeanVanillaOption::EuropeanVanillaOption;
	optionType GetOptionType() override
	{
		return optionType::call;
	}
	double payoff(double cours) override
	{
		if (cours - getStrike()  >= 0)
		{
			return cours - getStrike();
		}
		return 0;
	}

};

