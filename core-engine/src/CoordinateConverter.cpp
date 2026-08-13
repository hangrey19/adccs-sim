#include "CoordinateConverter.h"
#include <cmath>

CartesianPos CoordinateConverter::polarToCartesian(float range_m, float azimuth_rad, float elevation_rad) {
    CartesianPos pos;
    
    pos.x = range_m * std::cos(elevation_rad) * std::sin(azimuth_rad);
    pos.y = range_m * std::cos(elevation_rad) * std::cos(azimuth_rad);
    pos.z = range_m * std::sin(elevation_rad);

    return pos;
}