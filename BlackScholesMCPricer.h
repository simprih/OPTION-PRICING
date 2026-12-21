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
    Option* _option;
    double _asset_price, _interest_rate, _volatility;
    int _nbPaths = 0; // number of paths already generated
    double _sumPayoffs = 0; // sum of the discounted payoffs
    double _sumSquares = 0; // sum of the squares of the discounted payoffs

    public:
    BlackScholesMCPricer(Option* option, double initial_price, double interest_rate, double volatility) : _option(option), _asset_price(initial_price), _interest_rate(interest_rate), _volatility(volatility)
    {
        // Invalid entries
        if(option == nullptr) {throw std::invalid_argument("BlackScholesMCPricer: option can not be a nullptr");}
        if(option->isAmericanOption()) {throw std::invalid_argument("BlackScholesMCPricer: American options are not supported");}
        if(initial_price <= 0) {throw std::invalid_argument("BlackScholesMCPricer: initial_price must be positive");}
        if(volatility < 0) {throw std::invalid_argument("BlackScholesMCPricer: volatility must be nonnegative");}
    }

    int getNbPaths() const {return _nbPaths;}

    void generate(int nb_paths)
    {
        if(nb_paths <= 0) {throw std::invalid_argument("BlackScholesMCPricer: nb_paths must be positive");}

        // Dates of the path (only the expiry for a European option)
        std::vector<double> dates;
        if(_option->isAsianOption())
        {
            AsianOption* asian = dynamic_cast<AsianOption*>(_option);
            dates = asian->getTimeSteps();
        }
        else
        {
            dates.push_back(_option->getExpiry());
        }

        const double discount = std::exp(-_interest_rate * _option->getExpiry());
        std::vector<double> path(dates.size());
        for (int p = 0; p < nb_paths; p++)
        {
            double S = _asset_price;
            double previousDate = 0.0;

            for (std::size_t k = 0; k < dates.size(); k++)
            {
                const double dt = dates[k] - previousDate;
                const double Z = MT::rand_norm();
                S = S * std::exp((_interest_rate - 0.5 * _volatility * _volatility) * dt + _volatility * std::sqrt(dt) * Z);
                path[k] = S;
                previousDate = dates[k];
            }

            const double payoff = discount * _option->payoffPath(path);
            _sumPayoffs += payoff;
            _sumSquares += payoff * payoff;
        }
        _nbPaths += nb_paths;
    }

    double operator()() const
    {
        if(_nbPaths == 0) {throw std::runtime_error("BlackScholesMCPricer: no path generated yet");}
        return _sumPayoffs / _nbPaths;
    }

    // 95% confidence interval
    std::vector<double> confidenceInterval() const
    {
        if(_nbPaths < 2) {throw std::runtime_error("BlackScholesMCPricer: at least 2 paths are needed");}
        if(_nbPaths < 100) {return {-INFINITY, INFINITY};} // too few paths: infinite interval

        const double mean = _sumPayoffs / _nbPaths;
        double variance = (_sumSquares - _nbPaths * mean * mean) / (_nbPaths - 1);
        if(variance < 0) {variance = 0;} // rounding errors
        const double halfWidth = 1.96 * std::sqrt(variance / _nbPaths); // 1.96 is the 97.5% quantile of N(0,1)
        return {mean - halfWidth, mean + halfWidth};
    }
};
