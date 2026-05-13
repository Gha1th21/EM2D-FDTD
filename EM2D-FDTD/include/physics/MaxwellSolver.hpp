#ifndef MAXWELLSOLVER_HPP
#define MAXWELLSOLVER_HPP

#include "core/Field2D.hpp"
#include "physics/Source.hpp"

class MaxwellSolver {
public:
	MaxwellSolver(Field2D& field, const Source& source, double dt);

	void step();

	double time() const;

	int stepNumber() const;

private:
	Field2D& field_;
	const Source& source_;

	double dt_;
	double time_;
	int stepNumber_;

	void updateH();
	void updateE();
};

#endif
