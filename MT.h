#pragma once
#include <random>

class MT
{
private:
	std::mt19937 _gen;
	MT() : _gen(std::random_device{}()) //Prive pour que personne d'autre ne puisse créer MT (par def d'un singleton)
	{
	}
	MT(const MT&) = delete; //interdit la copie
	MT& operator=(const MT&) = delete;
	static MT& getInstance()
	{
		static MT instance;
		return instance;
	}

public:
	static double rand_unif()
	{
		std::uniform_real_distribution<double> loi(0.0, 1.0);
		return loi(getInstance()._gen);
	}
	static double rand_norm()
	{
		std::normal_distribution<double> loi(0.0, 1.0);
		return loi(getInstance()._gen);
	}
};

