#include "Option.h"
#include "PutOption.h"
#include "CallOption.h"
#include "BlackScholesPricer.h"
#include "EuropeanVanillaOption.h"
#include "BinaryTree.h"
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

    // PutOption put (1.0,100.0);
    // BlackScholesPricer pricer1 (&put, 100.0, 0.05, 0.2);
    // cout << pricer1() << endl;
    // cout << pricer1.delta() << endl;

    // CallOption call (1.0,100.0);
    // BlackScholesPricer pricer2 (&call, 100.0, 0.05, 0.2);
    // cout << pricer2() << endl;
    // cout << pricer2.delta() << endl;

    // Test BinaryTree : même motif que la figure 2 du sujet
    for (int N : {3, 5})
    {
        BinaryTree<double> tree;
        tree.setDepth(N);
        for (int n = 0; n <= N; n++)
        {
            for (int i = 0; i <= n; i++)
            {
                if (i % 2 == 0) {tree.setNode(n, i, 20 * (n + i));}
                else {tree.setNode(n, i, 0);}
            }
        }
        tree.display();
    }

    // Test en bool (servira pour les options américaines)
    BinaryTree<bool> exercise;
    exercise.setDepth(2);
    exercise.setNode(2, 1, true);
    exercise.display();

    // Test d'un indice invalide
    try
    {
        BinaryTree<double> t;
        t.setDepth(2);
        t.getNode(3, 0);
    }
    catch (const std::out_of_range& e)
    {
        std::cout << e.what() << std::endl;
    }

    

    return 0;

}