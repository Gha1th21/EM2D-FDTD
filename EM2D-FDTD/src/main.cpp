#include "core/Constants.hpp"
#include "core/Grid2D.hpp"
#include "core/Field2D.hpp"
#include "physics/Source.hpp"
#include "physics/MaxwellSolver.hpp"
#include "io/DataExporter.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>

int main() {
	try {
		const int nx = 200;
		const int ny = 200;

		const double dx = 1.0e-3;   // 1 mm
		const double dy = 1.0e-3;   // 1 mm

		Grid2D grid(nx, ny, dx, dy);
		Field2D field(grid);

		// ===================== TIME STEP =====================
		//
		// Courant stability condition for 2D FDTD:
		//
		// dt <= 1 / (c0 * sqrt(1/dx^2 + 1/dy^2))
		//
		// Since dx = dy, this becomes approximately:
		//
		// dt <= dx / (c0 * sqrt(2))

		const double courantFactor = 0.99;

		const double dt = courantFactor /
			(constants::C0 * std::sqrt((1.0 / (dx * dx)) + (1.0 / (dy * dy))));

		// ===================== SOURCE SETTINGS =====================

		const int sourceI = nx / 2;
		const int sourceJ = ny / 2;

		const double amplitude = 1.0;
		const double t0 = 30.0e-12;    // pulse peak time
		const double tau = 10.0e-12;   // pulse width

		Source source(sourceI, sourceJ, amplitude, t0, tau);

		// ===================== SOLVER AND EXPORTER =====================

		MaxwellSolver solver(field, source, dt);
		DataExporter exporter("output/fields");

		// ===================== SIMULATION LOOP =====================

		const int totalSteps = 500;
		const int exportEvery = 5;

		std::cout << "Starting 2D FDTD simulation...\n";
		std::cout << "Grid: " << nx << " x " << ny << "\n";
		std::cout << "dx = " << dx << " m\n";
		std::cout << "dy = " << dy << " m\n";
		std::cout << "dt = " << dt << " s\n";

		for (int n = 0; n < totalSteps; n++) {
			solver.step();

			if (n % exportEvery == 0) {
				exporter.writeEz(field, n);
				std::cout << "Exported step " << n << "\n";
			}
		}

		std::cout << "Simulation finished successfully.\n";
	}
	catch (const std::exception& e) {
		std::cerr << "Error: " << e.what() << "\n";
		return 1;
	}

	return 0;
}
