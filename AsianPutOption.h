#pragma once
#include "AsianOption.h"
#include <vector>
#include <stdexcept>

class AsianPutOption : public AsianOption
{
private:
	double _strike;
public:
	AsianPutOption(std::vector<double> timeSteps, double strike) : AsianOption(timeSteps)
	{
		if (strike < 0)
		{
			throw std::invalid_argument("Le strike doit etre positif ou nul");
		}
		this->_strike = strike;
	}

	double payoff(double cours) const override
	{
		if (cours <= _strike)
		{
			return _strike - cours;
		}
		return 0;
	}
};
