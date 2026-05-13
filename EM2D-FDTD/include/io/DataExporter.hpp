#ifndef DATAEXPORTER_HPP
#define DATAEXPORTER_HPP

#include "core/Field2D.hpp"

#include <string>

class DataExporter {
public:
	explicit DataExporter(const std::string& outputDirectory);

	void writeEz(const Field2D& field, int step) const;

private:
	std::string outputDirectory_;

	std::string makeFilename(int step) const;
};

#endif
