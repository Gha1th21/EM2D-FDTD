#include "core/Field2D.hpp"

#include <algorithm>


Field2D::Field2D(const Grid2D& grid)
	: grid_(grid),
	  ez_(grid.size(), 0.0),
	  hx_(grid.size(), 0.0),
	  hy_(grid.size(), 0.0)
{
}

double& Field2D::ez(int i, int j) {
	return ez_[grid_.index(i, j)];
}

const double& Field2D::ez(int i, int j) const {
	return ez_[grid_.index(i, j)];
}

double& Field2D::hx(int i, int j) {
	return hx_[grid_.index(i, j)];
}

const double& Field2D::hx(int i, int j) const {
	return hx_[grid_.index(i, j)];
}

double& Field2D::hy(int i, int j) {
	return hy_[grid_.index(i, j)];
}

const double& Field2D::hy(int i, int j) const {
	return hy_[grid_.index(i, j)];
}

void Field2D::clear() {
	std::fill(ez_.begin(), ez_.end(), 0.0);
	std::fill(hx_.begin(), hx_.end(), 0.0);
	std::fill(hy_.begin(), hy_.end(), 0.0);
}

const Grid2D& Field2D::grid() const {
	return grid_;
}
