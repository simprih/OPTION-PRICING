#pragma once
#include <random>

class MT
{
    private:
    std::mt19937 _gen;
    MT() : _gen(std::random_device{}()) {} // private so that nobody else can create a MT (singleton)
    MT(const MT&) = delete; // no copy
    MT& operator=(const MT&) = delete;

    static MT& getInstance()
    {
        static MT instance; // created only once
        return instance;
    }

    public:
    static double rand_unif()
    {
        std::uniform_real_distribution<double> distribution(0.0, 1.0);
        return distribution(getInstance()._gen);
    }

    static double rand_norm()
    {
        static std::normal_distribution<double> distribution(0.0, 1.0);
        return distribution(getInstance()._gen);
    }
};
