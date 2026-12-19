#pragma once
#include "Option.h"
#include "AsianOption.h"
#include "MT.h"
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <vector>

class BlackScholesMCPricer
{
private:
	Option* option;
	double asset_price;
	double interest_rate;
	double volatility;
	int nbPaths;//nombre de chemins deja generes
	double sommePayoffs;//somme des payoffs actualises
	double sommeCarres;//somme des carres des payoffs actualises

public:
	BlackScholesMCPricer(Option* option, double initial_price, double interest_rate, double volatility)
	{
		if (option == nullptr)
		{
			throw std::invalid_argument("Le pointeur vers l'option est nul");
		}
		if (initial_price <= 0 || volatility < 0)
		{
			throw std::invalid_argument("S0 doit etre > 0 et la volatilite >= 0");
		}
		this->option = option;
		this->asset_price = initial_price;
		this->interest_rate = interest_rate;
		this->volatility = volatility;
		nbPaths = 0;
		sommePayoffs = 0;
		sommeCarres = 0;
	}
	int getNbPaths() const
	{
		return nbPaths;
	}

	void generate(int nb_paths)
	{
		if (nb_paths <= 0)
		{
			throw std::invalid_argument("Le nombre de chemins doit etre strictement positif");
		}
		std::vector<double> dates;
		if (option->isAsianOption())
		{
			AsianOption* asiatique = dynamic_cast<AsianOption*>(option);
			dates = asiatique->getTimeSteps();
		}
		else
		{
			dates.push_back(option->getExpiry());
		}
		const double actualisation = std::exp(-interest_rate * option->getExpiry());
		for (int p = 0; p < nb_paths; p++)
		{
			std::vector<double> chemin;  
			double S = asset_price;
			double tPrecedent = 0.0;

			for (std::size_t k = 0; k < dates.size(); k++)
			{
				const double dt = dates[k] - tPrecedent;
				const double Z = MT::rand_norm();
				S = S * std::exp((interest_rate - 0.5 * volatility * volatility) * dt + volatility * std::sqrt(dt) * Z);
				chemin.push_back(S);
				tPrecedent = dates[k];
			}

			const double payoff = actualisation * option->payoffPath(chemin);
			sommePayoffs += payoff;
			sommeCarres += payoff * payoff;
		}
		nbPaths += nb_paths;
	}
	double operator()() const
	{
		if (nbPaths == 0)
		{
			throw std::runtime_error("Estimation indefinie : aucun chemin genere");
		}
		return sommePayoffs / nbPaths;
	}

	std::vector<double> confidenceInterval() const //par l'enoncé l'interval de confiance 95%
	{
		if (nbPaths < 2)
		{
			throw std::runtime_error("Il faut au moins 2 chemins pour un intervalle de confiance");
		}
		const double moyenne = sommePayoffs / nbPaths;
		double variance = (sommeCarres - nbPaths * moyenne * moyenne) / (nbPaths - 1);
		if (variance < 0)
		{
			variance = 0;  
		}
		const double demiLargeur = 1.96 * std::sqrt(variance / nbPaths); //1.96 c'est le quantile N(0,1) a 95%
		return { moyenne - demiLargeur, moyenne + demiLargeur };
	}
};
