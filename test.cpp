# include "Option.h"
#include <iostream>
using namespace std;


class TestOption : public Option 
{
    public : 
    TestOption(double expiry) : Option(expiry){}
    double payoff(double z) const override {return z;}
};

int main()
{
    Option* p = new TestOption(10.0);
    cout << p->payoff(100) << endl;
    cout << p->getExpiry() << endl;
    delete p;
    return 0;

}