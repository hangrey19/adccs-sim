#include "CoordinateConverter.h"
#include <cmath>

CartesianPos CoordinateConverter::polarToCartesian(float range_m, float azimuth_rad, float elevation_rad) {
    CartesianPos pos;
    // Quy uoc: azimuth = 0 tai Nam, tang nguoc chieu kim dong ho (quy uoc phao phong khong)
    pos.x = range_m * std::cos(elevation_rad) * std::sin(azimuth_rad);
    pos.y = -range_m * std::cos(elevation_rad) * std::cos(azimuth_rad);
    pos.z = range_m * std::sin(elevation_rad);
    return pos;
}
