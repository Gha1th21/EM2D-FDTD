#ifndef FIELD2D_HPP
#define FIELD2D_HPP

#include "core/Grid2D.hpp"

#include <vector>

class Field2D {
public:
	explicit Field2D(const Grid2D& grid);

	double& ez(int i, int j);
	const double& ez(int i, int j) const;

	double& hx(int i, int j);
	const double& hx(int i, int j) const;

	double& hy(int i, int j);
	const double& hy(int i, int j) const;

	void clear();

	const Grid2D& grid() const;

private:
	const Grid2D& grid_;

	std::vector<double> ez_;
	std::vector<double> hx_;
	std::vector<double> hy_;
};

#endif
