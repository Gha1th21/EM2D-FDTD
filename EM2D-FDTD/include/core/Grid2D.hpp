#ifndef GRID2D_HPP
#define GRID2D_HPP

#include <cstddef>

class Grid2D {
public:
	Grid2D(int nx, int ny, double dx, double dy);

	int nx() const;
	int ny() const;

	double dx() const;
	double dy() const;

	std::size_t size() const;

	std::size_t index(int i, int j) const;

	bool inside(int i, int j) const;

	double x(int i) const;
	double y(int j) const;

private:
	int nx_;
	int ny_;

	double dx_;
	double dy_;
};

#endif
