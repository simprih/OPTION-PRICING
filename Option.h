#pragma once // avoid class redefinition errors

#include <vector>

class Option
{
    private:
    double _expiry;

    public:
    Option(double expiry);
    virtual ~Option() = default; // virtual destructor (mandatory since Option has a virtual method)

    double getExpiry() const; 

    virtual double payoff(double z) const = 0; // z is the underlying price

    virtual double payoffPath(const std::vector<double>& v) const; // payoff of a path (by default: payoff of the last price)
    virtual bool isAsianOption() const; // false by default
    virtual bool isAmericanOption() const; // false by default

    

};