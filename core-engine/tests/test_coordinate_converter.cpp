#include "CoordinateConverter.h"
#include <cassert>
#include <cmath>
#include <cstdio>

// Test don gian dung <cassert> - chua can Google Test/Catch2 (se dung tu Ngay 8
// cho Ring Buffer, vi luc do can test phuc tap hon). Muc tieu hom nay: verify
// nhanh cong thuc dung, khong can framework nang.

const float EPSILON = 0.5f;  // sai so cho phep (met) khi so sanh - float co sai so lam tron nho

bool approxEqual(float a, float b) {
    return std::fabs(a - b) < EPSILON;
}

void runTest(const char* name, float range, float azimuth_deg, float elevation_deg,
             float expectedX, float expectedY, float expectedZ,
             int& testsRun, int& testsPassed) {
    float azimuth_rad = azimuth_deg * static_cast<float>(M_PI) / 180.0f;
    float elevation_rad = elevation_deg * static_cast<float>(M_PI) / 180.0f;

    CartesianPos pos = CoordinateConverter::polarToCartesian(range, azimuth_rad, elevation_rad);

    testsRun++;
    bool pass = approxEqual(pos.x, expectedX) &&
                approxEqual(pos.y, expectedY) &&
                approxEqual(pos.z, expectedZ);

    printf("%-30s range=%.0f az=%.0fdeg el=%.0fdeg -> x=%7.1f y=%7.1f z=%7.1f  [%s]\n",
           name, range, azimuth_deg, elevation_deg, pos.x, pos.y, pos.z,
           pass ? "PASS" : "FAIL");

    if (!pass) {
        printf("    Ky vong: x=%.1f y=%.1f z=%.1f\n", expectedX, expectedY, expectedZ);
    }

    if (pass) testsPassed++;
}

int main() {
    int testsRun = 0;
    int testsPassed = 0;

    // Cac test case tu bang trong docs/PROTOCOL.md muc 1
    // Quy uoc: azimuth=0 tai Nam, tang NGUOC chieu kim dong ho

    runTest("South (az=0)",      1000.0f,   0.0f, 0.0f,     0.0f, -1000.0f,    0.0f, testsRun, testsPassed);
    runTest("East (az=90)",      1000.0f,  90.0f, 0.0f,  1000.0f,     0.0f,    0.0f, testsRun, testsPassed);
    runTest("North (az=180)",    1000.0f, 180.0f, 0.0f,     0.0f,  1000.0f,    0.0f, testsRun, testsPassed);
    runTest("West (az=270)",     1000.0f, 270.0f, 0.0f, -1000.0f,     0.0f,    0.0f, testsRun, testsPassed);
    runTest("Straight up",       1000.0f,   0.0f, 90.0f,    0.0f,     0.0f, 1000.0f, testsRun, testsPassed);

    // Test case tu nghi them: az=45deg (Dong-Nam theo quy uoc moi, giua Nam va Dong)
    // Tinh tay: x = 1000*cos(0)*sin(45deg) = 707.1
    //           y = -1000*cos(0)*cos(45deg) = -707.1
    runTest("South-East (az=45)", 1000.0f, 45.0f, 0.0f,   707.1f,  -707.1f,    0.0f, testsRun, testsPassed);

    printf("\n=== %d/%d tests passed ===\n", testsPassed, testsRun);
    return (testsPassed == testsRun) ? 0 : 1;
}
