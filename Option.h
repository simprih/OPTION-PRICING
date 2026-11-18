#pragma once
class Option
{
private:
	double _expiry;

public:
	Option(double expiry)
	{
		this-> _expiry = expiry;
	}
	double getExpiry() const
	{
		return _expiry;
	}
	virtual double payoff(double cours) = 0;

	virtual ~Option() = default;
};

