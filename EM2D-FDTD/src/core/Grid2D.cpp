#include "core/Grid2D.hpp"

#include <stdexcept>

Grid2D::Grid2D(int nx, int ny, double dx, double dy)
    : nx_(nx), ny_(ny), dx_(dx), dy_(dy)
{
    if (nx_ <= 0 || ny_ <= 0) {
        throw std::invalid_argument("Grid dimensions must be positive.");
    }

    if (dx_ <= 0.0 || dy_ <= 0.0) {
        throw std::invalid_argument("Grid spacing must be positive.");
    }
}

int Grid2D::nx() const {
    return nx_;
}

int Grid2D::ny() const {
    return ny_;
}

double Grid2D::dx() const {
    return dx_;
}

double Grid2D::dy() const {
    return dy_;
}

std::size_t Grid2D::size() const {
    return static_cast<std::size_t>(nx_) * static_cast<std::size_t>(ny_);
}

std::size_t Grid2D::index(int i, int j) const {
    if (!inside(i, j)) {
        throw std::out_of_range("Grid index is out of range.");
    }

    return static_cast<std::size_t>(j) * static_cast<std::size_t>(nx_)
         + static_cast<std::size_t>(i);
}

bool Grid2D::inside(int i, int j) const {
    return (i >= 0 && i < nx_ && j >= 0 && j < ny_);
}

double Grid2D::x(int i) const {
    if (i < 0 || i >= nx_) {
        throw std::out_of_range("Grid x-index is out of range.");
    }

    return i * dx_;
}

double Grid2D::y(int j) const {
    if (j < 0 || j >= ny_) {
        throw std::out_of_range("Grid y-index is out of range.");
    }

    return j * dy_;
}
