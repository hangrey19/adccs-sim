#pragma once

// Quy uoc he toa do (xem docs/PROTOCOL.md muc 1):
//   x = Dong (East), y = Bac (North), z = Len (Up)
//   azimuth = 0 tai Nam, tang NGUOC chieu kim dong ho (quy uoc phao phong khong)
//   elevation = 0 tai mat phang ngang cua tram quan sat

struct CartesianPos {
    float x;
    float y;
    float z;
};

class CoordinateConverter {
public:
    // Chuyen doi toa do cuc (do radar "do" duoc) sang Cartesian noi bo
    // dung cho Kalman Filter / Ring Buffer.
    //
    // Cong thuc (xem docs/PROTOCOL.md muc 1):
    //   x = range * cos(elevation) * sin(azimuth)
    //   y = -range * cos(elevation) * cos(azimuth)
    //   z = range * sin(elevation)
    static CartesianPos polarToCartesian(float range_m, float azimuth_rad, float elevation_rad);
};
