#include "physics/Source.hpp"

#include <cmath>
#include <stdexcept>

Source::Source(int i, int j, double amplitude, double t0, double tau)
	: i_(i),
	  j_(j),
	  amplitude_(amplitude),
	  t0_(t0),
	  tau_(tau)
{
	if (tau_ <= 0.0) {
		throw std::invalid_argument("Source tau must be positive.");
	}
}

void Source::apply(Field2D& field, double time) const {
	if (!field.grid().inside(i_, j_)) {
		throw std::out_of_range("Source position is outside the grid.");
	}

	field.ez(i_, j_) += value(time);
}

double Source::value(double time) const {
	const double arg = (time - t0_) / tau_;

	return amplitude_ * std::exp(-(arg * arg));
}

int Source::i() const {
	return i_;
}

int Source::j() const {
	return j_;
}
