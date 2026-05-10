#ifndef SOURCE_HPP
#define SOURCE_HPP

#include "core/Field2D.hpp"

class Source {
public:
	Source(int i, int j, double amplitude, double t0, double tau);

	void apply(Field2D& field, double time) const;

	int i() const;
	int j() const;

private:
	int i_;
	int j_;

	double amplitude_;
	double t0_;
	double tau_;

	double value(double time) const;
};

#endif
