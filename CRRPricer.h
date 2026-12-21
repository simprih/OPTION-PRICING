#pragma once

#include "Option.h"
#include "BinaryTree.h"
#include <cmath>
#include <algorithm>
#include <stdexcept>

class CRRPricer
{
private:
    Option* option;
    int depth;
    double asset_price;
    double up;
    double down;
    double interest_rate;
    BinaryTree<double> _H; 
    BinaryTree<bool> _exercise;
    bool _computed = false;
    double _q; // risk-neutral probability

    double S(int n, int i) const
    {
        return asset_price * std::pow(1.0 + up, i) * std::pow(1.0 + down, n - i);
    }

public:
    CRRPricer(Option* option, int depth, double asset_price, double up,
        double down, double interest_rate)
        {
        if (option == nullptr)
        {
            throw std::invalid_argument("Le pointeur vers l'option est nul");
        }
        if (option->isAsianOption())
        {
            throw std::invalid_argument("CRRPricer: Asian options are not supported");
        }
        if (!std::isfinite(asset_price) || asset_price <= 0.0)
        {
            throw std::invalid_argument("S0 doit etre fini et strictement positif");
        }
        if (!std::isfinite(up) || !std::isfinite(down) || !std::isfinite(interest_rate)
            || !(down > -1.0 && down < interest_rate && interest_rate < up))
        {
            throw std::invalid_argument(" -1 < D < R < U");
        }

        this->option = option;
        this->depth = depth;
        this->asset_price = asset_price;
        this->up = up;
        this->down = down;
        this->interest_rate = interest_rate;
        _H.setDepth(depth);
        _exercise.setDepth(depth);
        _q = (interest_rate - down) / (up - down);
    }

    // Black-Scholes approximation
    CRRPricer(Option* option, int depth, double asset_price, double r, double volatility)
    {
        if(option == nullptr) {throw std::invalid_argument("CRRPricer: option can not be a nullptr");}
        if(option->isAsianOption()) {throw std::invalid_argument("CRRPricer: Asian options are not supported");}
        if(asset_price <= 0) {throw std::invalid_argument("CRRPricer: asset_price must be positive");}
        if(volatility < 0) {throw std::invalid_argument("CRRPricer: volatility must be nonnegative");}

        double h = 0;
        if(depth > 0) {h = option->getExpiry() / depth;}

        this->option = option;
        this->depth = depth;
        this->asset_price = asset_price;
        up = std::exp((r + volatility*volatility / 2.0) * h + volatility * std::sqrt(h)) - 1;
        down = std::exp((r + volatility*volatility / 2.0) * h - volatility * std::sqrt(h)) - 1;
        interest_rate = std::exp(r * h) - 1;

        if(volatility * std::sqrt(h) == 0)
        {
            _q = 0.5; // degenerate case (but valid): U = D = R, any q gives the same price
        }
        else
        {
            if(down >= interest_rate || interest_rate >= up) {throw std::invalid_argument("CRRPricer: arbitrage, we must have D < R < U");}
            _q = (interest_rate - down) / (up - down);
        }
        _H.setDepth(depth);
        _exercise.setDepth(depth);
    }

    void compute()
    {
        // At the expiry date N
        for (int i = 0; i <= depth; i++)
        {
            _H.setNode(depth, i, option->payoff(S(depth, i)));
            if(option->isAmericanOption()) {_exercise.setNode(depth, i, true);}
        }

        // Before the expiry date (backward)
        for (int n = depth - 1; n >= 0; n--)
        {
            for (int i = 0; i <= n; i++)
            {
                double prix = (_q * _H.getNode(n + 1, i + 1) + (1 - _q) * _H.getNode(n + 1, i)) / (1 + interest_rate);
                if(option->isAmericanOption())
                {
                    double intrinsic = option->payoff(S(n, i));
                    if(intrinsic >= prix) {_exercise.setNode(n, i, true);}
                    prix = std::max(prix, intrinsic);
                }
                _H.setNode(n, i, prix);
            }
        }
        _computed = true;
    }

    double get(int n, int i)
    {
        if (!_computed)
        {
            compute();
        }
        return _H.getNode(n, i);
    }

    bool getExercise(int n, int i)
    {
        if(!_computed) {compute();}
        return _exercise.getNode(n, i);
    }

    double operator()(bool closed_form = false)
    {
        if(!closed_form) {return get(0, 0);}
        if(option->isAmericanOption()) {throw std::invalid_argument("CRRPricer: no closed form for American options");}

        // With logs, because N! is too big when N is large
        double somme = 0;
        double logCoeff = 0; // log of N! / (i!(N-i)!)
        for (int i = 0; i <= depth; i++)
        {
            double proba = std::exp(logCoeff + i * std::log(_q) + (depth - i) * std::log(1 - _q));
            somme += proba * option->payoff(S(depth, i));
            logCoeff += std::log(depth - i) - std::log(i + 1); // next coefficient
        }
        return somme / std::pow(1 + interest_rate, depth);
    }
};
