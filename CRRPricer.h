#pragma once
#include "Option.h"
#include "BinaryTree.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

class CRRPricer
{
    private:
    Option* _option;
    int _depth;
    double _asset_price, _up, _down, _interest_rate;
    double _q; // risk-neutral probability
    BinaryTree<double> _H; // option prices
    BinaryTree<bool> _exercise; // true if the American option should be exercised
    bool _computed = false;
    bool _recursive = false; // true to use the recursive version of compute() (same results, but slower)
    BinaryTree<bool> _done; // only for the recursive version: true if the node is already computed

    // Asset price at step n after i up moves
    double S(int n, int i) const
    {
        return _asset_price * std::pow(1.0 + _up, i) * std::pow(1.0 + _down, n - i);
    }

    // Bonus: recursive version of the CRR procedure (no loop)
    // The loops are faster, so they are used by default, but we found this version interesting to write:
    // it follows the formula directly, since H(n,i) needs H(n+1,i+1) and H(n+1,i)
    // Without _done, the same nodes would be computed again and again (about 2^N calls)
    void computeNode(int n, int i)
    {
        if(_done.getNode(n, i)) {return;} // each node is computed only once

        if(n == _depth) // at the expiry date N
        {
            _H.setNode(n, i, _option->payoff(S(n, i)));
            if(_option->isAmericanOption()) {_exercise.setNode(n, i, true);}
        }
        else // before the expiry date
        {
            computeNode(n + 1, i + 1);
            computeNode(n + 1, i);
            double price = (_q * _H.getNode(n + 1, i + 1) + (1 - _q) * _H.getNode(n + 1, i)) / (1 + _interest_rate);
            if(_option->isAmericanOption())
            {
                double intrinsic = _option->payoff(S(n, i));
                _exercise.setNode(n, i, intrinsic >= price);
                price = std::max(price, intrinsic);
            }
            _H.setNode(n, i, price);
        }
        _done.setNode(n, i, true);
    }

    public:
    CRRPricer(Option* option, int depth, double asset_price, double up, double down, double interest_rate) : _option(option), _depth(depth), _asset_price(asset_price), _up(up), _down(down), _interest_rate(interest_rate)
    {
        // Invalid entries
        if(option == nullptr) {throw std::invalid_argument("CRRPricer: option can not be a nullptr");}
        if(option->isAsianOption()) {throw std::invalid_argument("CRRPricer: Asian options are not supported");}
        if(!std::isfinite(asset_price) || asset_price <= 0) {throw std::invalid_argument("CRRPricer: asset_price must be positive");}
        if(!std::isfinite(up) || !std::isfinite(down) || !std::isfinite(interest_rate)) {throw std::invalid_argument("CRRPricer: up, down and interest_rate must be finite");}
        if(down <= -1) {throw std::invalid_argument("CRRPricer: down must be greater than -1");}
        if(down >= interest_rate || interest_rate >= up) {throw std::invalid_argument("CRRPricer: arbitrage, we must have D < R < U");}

        _q = (interest_rate - down) / (up - down);
        _H.setDepth(depth);
        _exercise.setDepth(depth);
    }

    // Black-Scholes approximation
    CRRPricer(Option* option, int depth, double asset_price, double r, double volatility) : _option(option), _depth(depth), _asset_price(asset_price)
    {
        if(option == nullptr) {throw std::invalid_argument("CRRPricer: option can not be a nullptr");}
        if(option->isAsianOption()) {throw std::invalid_argument("CRRPricer: Asian options are not supported");}
        if(asset_price <= 0) {throw std::invalid_argument("CRRPricer: asset_price must be positive");}
        if(volatility < 0) {throw std::invalid_argument("CRRPricer: volatility must be nonnegative");}
        if(depth <= 0) {throw std::invalid_argument("CRRPricer: depth must be positive");}

        const double h = option->getExpiry() / depth;

        _up = std::exp((r + volatility*volatility / 2.0) * h + volatility * std::sqrt(h)) - 1;
        _down = std::exp((r + volatility*volatility / 2.0) * h - volatility * std::sqrt(h)) - 1;
        _interest_rate = std::exp(r * h) - 1;

        if(volatility * std::sqrt(h) == 0)
        {
            _q = 0.5; // degenerate case (but valid): U = D = R, any q gives the same price
        }
        else
        {
            if(_down >= _interest_rate || _interest_rate >= _up) {throw std::invalid_argument("CRRPricer: arbitrage, we must have D < R < U");}
            _q = (_interest_rate - _down) / (_up - _down);
        }
        _H.setDepth(depth);
        _exercise.setDepth(depth);
    }

    void compute()
    {
        if(_recursive)
        {
            _done.setDepth(_depth);
            computeNode(0, 0);
            _computed = true;
            return;
        }

        // At the expiry date N
        for (int i = 0; i <= _depth; i++)
        {
            _H.setNode(_depth, i, _option->payoff(S(_depth, i)));
            if(_option->isAmericanOption()) {_exercise.setNode(_depth, i, true);}
        }

        // Before the expiry date (backward)
        for (int n = _depth - 1; n >= 0; n--)
        {
            for (int i = 0; i <= n; i++)
            {
                double price = (_q * _H.getNode(n + 1, i + 1) + (1 - _q) * _H.getNode(n + 1, i)) / (1 + _interest_rate);
                if(_option->isAmericanOption())
                {
                    double intrinsic = _option->payoff(S(n, i));
                    _exercise.setNode(n, i, intrinsic >= price);
                    price = std::max(price, intrinsic);
                }
                _H.setNode(n, i, price);
            }
        }
        _computed = true;
    }

    double get(int n, int i)
    {
        if(!_computed) {compute();}
        return _H.getNode(n, i);
    }

    bool getExercise(int n, int i)
    {
        if(!_computed) {compute();}
        return _exercise.getNode(n, i);
    }

    double operator()(bool closed_form = false)
    {
        // No closed form for American options: the tree is always used
        if(!closed_form || _option->isAmericanOption()) {return get(0, 0);}

        // With logs, because N! is too big when N is large
        double sum = 0;
        double logCoeff = 0; // log of N! / (i!(N-i)!)
        for (int i = 0; i <= _depth; i++)
        {
            double proba = std::exp(logCoeff + i * std::log(_q) + (_depth - i) * std::log(1 - _q));
            sum += proba * _option->payoff(S(_depth, i));
            if(i < _depth) {logCoeff += std::log(_depth - i) - std::log(i + 1);} // next coefficient
        }
        return sum / std::pow(1 + _interest_rate, _depth);
    }
};
