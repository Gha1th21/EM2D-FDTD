#include "physics/MaxwellSolver.hpp"

#include "core/Constants.hpp"

#include <stdexcept>

MaxwellSolver::MaxwellSolver(Field2D& field, const Source& source, double dt)
	: field_(field),
	  source_(source),
	  dt_(dt),
	  time_(0.0),
	  stepNumber_(0)
{
	if (dt_ <= 0.0) {
		throw std::invalid_argument("Time step dt must be positive.");
	}
}

void MaxwellSolver::step() {
	updateH();
	updateE();

	source_.apply(field_, time_);

	time_ += dt_;
	stepNumber_++;
}

void MaxwellSolver::updateH() {
	const Grid2D& grid = field_.grid();

	const int nx = grid.nx();
	const int ny = grid.ny();

	const double dx = grid.dx();
	const double dy = grid.dy();

	const double chx = dt_ / (constants::MU0 * dy);
	const double chy = dt_ / (constants::MU0 * dx);

	for (int j = 0; j < ny - 1; j++) {
		for (int i = 0; i < nx; i++) {
			field_.hx(i, j) -= chx * (field_.ez(i, j + 1) - field_.ez(i, j));
		}
	}

	for (int j = 0; j < ny; j++) {
		for (int i = 0; i < nx - 1; i++) {
			field_.hy(i, j) += chy * (field_.ez(i + 1, j) - field_.ez(i, j));
		}
	}
}

void MaxwellSolver::updateE() {
	const Grid2D& grid = field_.grid();

	const int nx = grid.nx();
	const int ny = grid.ny();

	const double dx = grid.dx();
	const double dy = grid.dy();

	const double cez = dt_ / constants::EPS0;

	for (int j = 1; j < ny - 1; j++) {
		for (int i = 1; i < nx - 1; i++) {
			const double dHy_dx = (field_.hy(i, j) - field_.hy(i - 1, j)) / dx;
			const double dHx_dy = (field_.hx(i, j) - field_.hx(i, j - 1)) / dy;

			field_.ez(i, j) += cez * (dHy_dx - dHx_dy);
		}
	}

	for (int i = 0; i < nx; i++) {
		field_.ez(i, 0) = 0.0;
		field_.ez(i, ny - 1) = 0.0;
	}

	for (int j = 0; j < ny; j++) {
		field_.ez(0, j) = 0.0;
		field_.ez(nx - 1, j) = 0.0;
	}
}

double MaxwellSolver::time() const {
	return time_;
}

int MaxwellSolver::stepNumber() const {
	return stepNumber_;
}
