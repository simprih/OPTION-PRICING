#include "Option.h"
#include "EuropeanVanillaOption.h"
#include <iostream>
#include <stdexcept>
using namespace std;


class TestOption : public Option 
{
    public : 
    TestOption(double expiry) : Option(expiry){}
    double payoff(double z) const override {return z;}
};

class TestVanilla : public EuropeanVanillaOption
{
    public :
    TestVanilla(double expiry, double strike) : EuropeanVanillaOption(expiry, strike) {}
    double payoff(double z) const override {return z;}
};


int main()
{
    // Option* p = new TestOption(10.0);
    // cout << p->payoff(100) << endl;
    // cout << p->getExpiry() << endl;

    Option* p = new TestVanilla (10.0, 100.0);
    cout << p->payoff(100) << endl;
    cout << p->getExpiry() << endl;

    try
    {
        TestVanilla bad(0,-1);
    } 
    catch(const std::invalid_argument& e) 
    {
        std::cout << e.what() << std::endl; // affiche le message
    }

    delete p;
    return 0;

}