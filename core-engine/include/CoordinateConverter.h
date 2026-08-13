#pragma once

// Quy uoc he toa do trong PROTOCOL.md
// x = Dong (East), y = Bac (North), z = Len (Up)
// azimuth = 0 tai Bac, tang theo chieu kim dong ho
// elevation = 0 tai mat phang ngang cua tram quan sat

struct CartesianPos 
{
    float x;
    float y;
    float z;
};

class CoordinateConverter {

public:
    // Chuyen doi toa do cuc sang Cartesian noi bo dung cho Kalman Filter / Ring Buffer
    // Cong thuc:
    // x = range * cos(elevation) * sin(azimuth)
    // y = range * cos(elevation) * cos(azimuth)
    // z = range * sin(elevation)

    static CartesianPos polarToCartesian(float range_m, float azimuth_rad, float elevation_rad);
};
