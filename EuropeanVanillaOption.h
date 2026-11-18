#pragma once
#include "Option.h"
#include <stdexcept>

class EuropeanVanillaOption : public Option
{
private:
	double _strike;
	friend class BlackScholesPricer;
protected:
	double getStrike() const
	{
		return _strike;
	}
public:
	enum class optionType { call, put };
	virtual optionType GetOptionType() = 0;
	EuropeanVanillaOption(double expiry, double strike) : Option(expiry)
	{
		if (strike < 0 || expiry < 0)
		{
			throw std::invalid_argument("Expiry and strike must be nonnegative");
		}
		this->_strike = strike;
	}

};

