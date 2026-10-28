#include "Option.h"
#include "PutOption.h"
#include "CallOption.h"
#include "BlackScholesPricer.h"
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

// class TestVanilla : public EuropeanVanillaOption
// {
//     public :
//     TestVanilla(double expiry, double strike) : EuropeanVanillaOption(expiry, strike) {}
//     double payoff(double z) const override {return z;}
// };


int main()
{
    // Option* p = new TestOption(10.0);
    // cout << p->payoff(100) << endl;
    // cout << p->getExpiry() << endl;

    // Option* p = new TestVanilla (10.0, 100.0);
    // cout << p->payoff(100) << endl;
    // cout << p->getExpiry() << endl;

    // try
    // {
    //     TestVanilla bad(0,-1);
    // } 
    // catch(const std::invalid_argument& e) 
    // {
    //     std::cout << e.what() << std::endl; // affiche le message
    // }

    // delete p;

    PutOption put (1.0,100.0);
    BlackScholesPricer pricer1 (&put, 100.0, 0.05, 0.2);
    cout << pricer1() << endl;
    cout << pricer1.delta() << endl;

    CallOption call (1.0,100.0);
    BlackScholesPricer pricer2 (&call, 100.0, 0.05, 0.2);
    cout << pricer2() << endl;
    cout << pricer2.delta() << endl;

    return 0;

}