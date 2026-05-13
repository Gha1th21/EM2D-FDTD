#include "io/DataExporter.hpp"

#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

// ===================== CONSTRUCTOR =====================

DataExporter::DataExporter(const std::string& outputDirectory)
	: outputDirectory_(outputDirectory)
{
	if (outputDirectory_.empty()) {
		throw std::invalid_argument("Output directory cannot be empty.");
	}
}

// ===================== WRITE EZ FIELD =====================

void DataExporter::writeEz(const Field2D& field, int step) const {
	const Grid2D& grid = field.grid();

	std::ofstream file(makeFilename(step));

	if (!file) {
		throw std::runtime_error("Failed to open output file.");
	}

	for (int j = 0; j < grid.ny(); j++) {
		for (int i = 0; i < grid.nx(); i++) {
			file << field.ez(i, j);

			if (i < grid.nx() - 1) {
				file << ",";
			}
		}

		file << "\n";
	}
}

// ===================== MAKE FILE NAME =====================

std::string DataExporter::makeFilename(int step) const {
	std::ostringstream filename;

	filename << outputDirectory_ << "/Ez_"
	         << std::setw(6) << std::setfill('0') << step
	         << ".csv";

	return filename.str();
}
