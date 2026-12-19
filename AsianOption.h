#pragma once
#include "Option.h"
#include <vector>
#include <stdexcept>


class AsianOption : public Option
{
private:
	std::vector<double> _timeSteps;
	static double derniereDate(const std::vector<double>& timeSteps)
	{
		if (timeSteps.empty())
		{
			throw std::invalid_argument("Il faut au moins une date");
		}
		for (std::size_t k = 0; k < timeSteps.size(); k++)
		{
			if (timeSteps[k] < 0)
			{
				throw std::invalid_argument("Les dates doivent etre positives");
			}
			if (k > 0 && timeSteps[k] <= timeSteps[k - 1])
			{
				throw std::invalid_argument("Les dates doivent etre croissantes");
			}
		}
		return timeSteps.back();
	}

public:
	AsianOption(std::vector<double> timeSteps) : Option(derniereDate(timeSteps))
	{
		this->_timeSteps = timeSteps;
	}
	std::vector<double> getTimeSteps() const
	{
		return _timeSteps;
	}
	double payoffPath(std::vector<double> v) const override
	{
		if (v.empty())
		{
			throw std::invalid_argument("Le chemin de prix est vide");
		}
		double somme = 0;
		for (std::size_t i = 0; i < v.size(); i++)
		{
			somme += v[i];
		}
		return payoff(somme / v.size());
	}

	bool isAsianOption() const override
	{
		return true;
	}	
};

