#pragma once

#include "Option.h"
#include "BinaryTree.h"
#include <cmath>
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
    bool _computed = false;

    // Prix de l'asset à l'instant n après i hausses et n - i baisses.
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
    }

    void compute()
    {
        _computed = false;
        const double q = (interest_rate - down) / (up - down);

        for (int i = 0; i <= depth; i++)
        {
            _H.setNode(depth, i, option->payoff(S(depth, i)));
        }

        for (int n = depth - 1; n >= 0; n--)
        {
            for (int i = 0; i <= n; i++)
            {
                const double prixHausse = _H.getNode(n + 1, i + 1);
                const double prixBaisse = _H.getNode(n + 1, i);
                const double prix = (q * prixHausse + (1.0 - q) * prixBaisse)
                    / (1.0 + interest_rate);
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

    double operator()(bool closed_form = false)
    {
        if (!closed_form)
        {
            return get(0, 0);
        }
        const long double q = (interest_rate - down) / (up - down);
        long double somme = 0.0L;
        long double coeff = 1.0L; // Premier coeff C(N,0) = 1.

        for (int i = 0; i <= depth; i++)
        {
            const long double probabilite = coeff * std::pow(q, i) * std::pow(1.0L - q, depth - i);
            somme += probabilite * option->payoff(S(depth, i));

            if (i < depth)
            {
                coeff *= (depth - i) / (i + 1.0L);
            }
        }
        return static_cast<double>(somme / std::pow(1.0L + interest_rate, depth));
    }
};
