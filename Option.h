# pragma once // avoid class redefination errors

class Option
{
    private:
    double _expiry;

    public:
    Option(double expiry);
    virtual ~Option() = default; // virtual destructor (mandatory since Option has a virtual method)

    double getExpiry() const; 

    virtual double payoff(double z) const = 0; // z is the underlying price

    

};