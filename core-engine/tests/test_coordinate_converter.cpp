#include "CoordinateConverter.h"
#include <cassert>
#include <cmath>
#include <cstdio>

// Test don gian dung <cassert> - chua can Google Test/Catch2 (se dung tu Ngay 8
// cho Ring Buffer, vi luc do can test phuc tap hon). Muc tieu hom nay: verify
// nhanh cong thuc dung, khong can framework nang.

const float EPSILON = 0.01f;  // sai so cho phep khi so sanh so thuc

bool approxEqual(float a, float b) {
    return std::fabs(a - b) < EPSILON;
}

int main() {
    int testsRun = 0;
    int testsPassed = 0;

    // TODO Test case 1: range=1000, azimuth=0, elevation=0
    //   Ky vong: x=0, y=1000, z=0  (muc tieu chinh huong Bac, cung mat phang)
    //
    // Vi du cach viet (dien so lieu that vao):
    // {
    //     CartesianPos pos = CoordinateConverter::polarToCartesian(/*range*/, /*azimuth*/, /*elevation*/);
    //     testsRun++;
    //     bool pass = approxEqual(pos.x, /*ky vong x*/) &&
    //                 approxEqual(pos.y, /*ky vong y*/) &&
    //                 approxEqual(pos.z, /*ky vong z*/);
    //     printf("Test 1 (North, level): x=%.3f y=%.3f z=%.3f -> %s\n",
    //            pos.x, pos.y, pos.z, pass ? "PASS" : "FAIL");
    //     if (pass) testsPassed++;
    // }


    // TODO Test case 2: range=1000, azimuth=PI/2 (90 do), elevation=0
    //   Ky vong: x=1000, y=0, z=0  (muc tieu chinh huong Dong)
    //   Luu y: dung M_PI/2.0f cho gia tri PI/2 (them #include <cmath> da co san o tren)


    // TODO Test case 3: range=1000, azimuth=0, elevation=PI/2 (90 do)
    //   Ky vong: x=0, y=0, z=1000  (muc tieu ngay tren dau tram quan sat)


    // TODO (tuy chon, khuyen khich): tu nghi them 1 test case cua rieng ban,
    // vi du azimuth=PI (180 do, huong Nam) hoac 1 goc "le" nhu 30 do,
    // tu tinh tay ket qua mong doi truoc khi chay code kiem tra.


    printf("\n=== %d/%d tests passed ===\n", testsPassed, testsRun);
    return (testsPassed == testsRun) ? 0 : 1;
}