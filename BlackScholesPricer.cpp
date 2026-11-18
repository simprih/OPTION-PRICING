#include "BlackScholesPricer.h"
#include <cmath>
#include <stdexcept>
using namespace std;

static double Phi(double x)
{
	return 0.5 * std::erfc(-x / std::sqrt(2.0));
}

double BlackScholesPricer::operator()() const
{
	double T = option->getExpiry();
	double K = option->_strike;
	if (T == 0.0 || K == 0.0)
	{
		return option->payoff(asset_price);
	}
	if (volatility == 0.0)
	{
		double coursFinal = asset_price * exp(interest_rate * T);
		return exp(-interest_rate * T) * option->payoff(coursFinal);
	}
	double d1 = (log(asset_price / K) + (interest_rate + (volatility*volatility) / 2) * T) / (volatility * sqrt(T));
	double d2 = d1 - volatility * sqrt(T);
	if (option->GetOptionType() == EuropeanVanillaOption::optionType::call)
	{
		return asset_price * Phi(d1) - K * exp(-interest_rate * T) * Phi(d2);
	}
	else if(option -> GetOptionType() == EuropeanVanillaOption::optionType::put)
	{
		return K * exp(-interest_rate * T) * Phi(-d2) - asset_price * Phi(-d1);
	}
	return 0; // Le prix est nul par default si l'option n'est ni un call, ni un put
}
double BlackScholesPricer::delta() const
{
	double T = option->getExpiry();
	double K = option->_strike;
	if (T == 0.0 || volatility == 0.0)
	{
		double seuil = K * exp(-interest_rate * T);

		if (asset_price == seuil)
		{
			throw std::domain_error("Delta is undefined at the exercise threshold");
		}

		if (asset_price < seuil &&
			option->GetOptionType() == EuropeanVanillaOption::optionType::put)
		{
			return -1.0;
		}

		if (asset_price > seuil &&
			option->GetOptionType() == EuropeanVanillaOption::optionType::call)
		{
			return 1.0;
		}

		return 0.0;
	}
	if (K == 0) // si le strike est nul
	{
		if (option->GetOptionType() == EuropeanVanillaOption::optionType::call)
		{
			return 1;
		}
		return 0;
	}
	if ((T > 0) && (K > 0) && (asset_price > 0) && (volatility > 0))
	{
		double d1 = (log(asset_price / K) + (interest_rate + (volatility * volatility) / 2) * T) / (volatility * sqrt(T));
		if (option->GetOptionType() == EuropeanVanillaOption::optionType::call)
		{
			return Phi(d1);
		}
		else if (option->GetOptionType() == EuropeanVanillaOption::optionType::put)
		{
			return Phi(d1) - 1;
		}
		return 0;
	}
	return 0; // delta par def si conditions pas respecté 
}
