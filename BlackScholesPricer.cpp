#include "BlackScholesPricer.h"
#include <cmath>
#include <stdexcept> 
#include <algorithm>

static double N(double x)
{
    return 0.5 * std::erfc(-x/std::sqrt(2));
}

BlackScholesPricer::BlackScholesPricer(EuropeanVanillaOption* option, double asset_price, double interest_rate, double volatility) : _option(option), _asset_price(asset_price), _interest_rate(interest_rate), _volatility(volatility) 
{
    // Invalid entries
    if(option == nullptr) {throw std::invalid_argument("BlackScholesPricer: option can not be a nullptr");}
    if(asset_price < 0) {throw std::invalid_argument("BlackScholesPricer: asset_price must be nonnegative");}
    if(volatility < 0) {throw std::invalid_argument("BlackScholesPricer: volatility must be nonnegative");}

} 


double BlackScholesPricer::operator()() const 
{
    if(_digital != nullptr) {return digitalPrice();}
    const double S = _asset_price;
    const double K = _option->_strike;
    const double T = _option->getExpiry();
    const double r = _interest_rate;
    const double sigma = _volatility;

    // Degenerate cases (but valid)
    if(sigma*std::sqrt(T) == 0 || K == 0 || S == 0)
    {
        if(_option->GetOptionType() == optionType::call) {return std::max(S - K*std::exp(-r*T), 0.0);}
        else {return std::max(K*std::exp(-r*T) - S, 0.0);}
    }

    const double d1 = (std::log(S/K) + (r + sigma*sigma / 2.0) * T) / (sigma * std::sqrt(T));
    const double d2 = d1 - sigma*std::sqrt(T);

    // Prices result
    if(_option->GetOptionType() == optionType::call)
    {
        return S*N(d1) - K*std::exp(-r*T)*N(d2);
    }
    else
    {
        return K*std::exp(-r*T)*N(-d2) - S*N(-d1);
    }
}

double BlackScholesPricer::delta() const
{
    if(_digital != nullptr) {return digitalDelta();}
    const double S = _asset_price;
    const double K = _option->_strike;
    const double T = _option->getExpiry();
    const double r = _interest_rate;
    const double sigma = _volatility;

    // Degenerate cases (but valid)
    if(sigma*std::sqrt(T) == 0 || K == 0 || S == 0)
    {
        if(_option->GetOptionType() == optionType::call) 
        {
            // Call delta results (degenerate cases)
            if(S >= K*std::exp(-r*T)) {return 1.0;}
            else {return 0.0;}
        }
        else 
        {
            // Put delta results (degenerate cases)
            if(S < K*std::exp(-r*T)) {return -1.0;}
            else {return 0.0;}
        }
    }

    const double d1 = (std::log(S/K) + (r + sigma*sigma / 2.0) * T) / (sigma * std::sqrt(T));

    // Delta result (normal cases)
    if(_option->GetOptionType() == optionType::call) {return N(d1);}
    else {return N(d1)-1.0;}
}

// Digital options
BlackScholesPricer::BlackScholesPricer(EuropeanDigitalOption* option, double asset_price, double interest_rate, double volatility) : _digital(option), _asset_price(asset_price), _interest_rate(interest_rate), _volatility(volatility)
{
    // Invalid entries
    if(option == nullptr) {throw std::invalid_argument("BlackScholesPricer: option can not be a nullptr");}
    if(asset_price < 0) {throw std::invalid_argument("BlackScholesPricer: asset_price must be nonnegative");}
    if(volatility < 0) {throw std::invalid_argument("BlackScholesPricer: volatility must be nonnegative");}
}

double BlackScholesPricer::digitalPrice() const
{
    const double S = _asset_price;
    const double K = _digital->_strike;
    const double T = _digital->getExpiry();
    const double r = _interest_rate;
    const double sigma = _volatility;

    // Degenerate cases (but valid)
    if(sigma*std::sqrt(T) == 0 || K == 0 || S == 0)
    {
        if(_digital->GetOptionType() == optionType::call)
        {
            if(S >= K*std::exp(-r*T)) {return std::exp(-r*T);}
            else {return 0.0;}
        }
        else
        {
            if(S <= K*std::exp(-r*T)) {return std::exp(-r*T);}
            else {return 0.0;}
        }
    }

    const double d2 = (std::log(S/K) + (r - sigma*sigma / 2.0) * T) / (sigma * std::sqrt(T));

    if(_digital->GetOptionType() == optionType::call) {return std::exp(-r*T)*N(d2);}
    else {return std::exp(-r*T)*N(-d2);}
}

double BlackScholesPricer::digitalDelta() const
{
    const double S = _asset_price;
    const double K = _digital->_strike;
    const double T = _digital->getExpiry();
    const double r = _interest_rate;
    const double sigma = _volatility;

    // Degenerate cases (but valid)
    if(sigma*std::sqrt(T) == 0 || K == 0 || S == 0) {return 0.0;}

    const double d2 = (std::log(S/K) + (r - sigma*sigma / 2.0) * T) / (sigma * std::sqrt(T));
    const double density = std::exp(-d2*d2 / 2.0) / std::sqrt(2 * std::acos(-1.0)); // N'(d2), acos(-1) = pi
    const double delta = std::exp(-r*T) * density / (S * sigma * std::sqrt(T));

    if(_digital->GetOptionType() == optionType::call) {return delta;}
    else {return -delta;}
}