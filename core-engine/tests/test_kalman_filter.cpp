#include "KalmanFilter.h"
#include <cstdio>
#include <cmath>

int main() {
    int testsRun = 0, testsPassed = 0;

    // Test: mo phong 1 muc tieu chuyen dong thang deu (vx=50, vy=0, vz=0),
    // co nhieu do +-3m, kiem tra sau ~5s ket qua Kalman phai hoi tu ve gan
    // dung gia tri that (vi tri VA van toc).
    {
        CartesianPos initial{0, 0, 0};
        KalmanFilter3D kf(initial, 1.0f, 25.0f);

        float trueX = 0, trueVx = 50.0f;
        float dt = 0.1f;
        int noisePattern[3] = {-3, 0, 3};

        for (int i = 0; i < 50; ++i) {
            trueX += trueVx * dt;
            CartesianPos measurement{
                trueX + static_cast<float>(noisePattern[i % 3]), 0.0f, 0.0f
            };

            kf.predict(dt);
            kf.update(measurement);
        }

        KalmanState finalState = kf.getState();

        testsRun++;
        // Sau 5s (50 buoc x 0.1s), ky vong vi tri gan dung (+-10m) va van toc
        // hoi tu gan 50 m/s (+-10 m/s) - khong doi hoi chinh xac tuyet doi vi
        // co nhieu ngau nhien, chi can XU HUONG HOI TU dung.
        bool pass = std::fabs(finalState.position.x - trueX) < 10.0f &&
                    std::fabs(finalState.velocity.x - trueVx) < 10.0f;

        printf("Test 1 (hoi tu ve chuyen dong that): pos=%.1f (true=%.1f) vel=%.1f (true=%.1f) [%s]\n",
               finalState.position.x, trueX, finalState.velocity.x, trueVx,
               pass ? "PASS" : "FAIL");
        if (pass) testsPassed++;
    }

    // Test: muc tieu DUNG YEN - Kalman khong duoc "tu bay ra" van toc gia
    {
        CartesianPos initial{100, 200, 50};
        KalmanFilter3D kf(initial, 1.0f, 25.0f);
        float dt = 0.1f;

        for (int i = 0; i < 30; ++i) {
            kf.predict(dt);
            kf.update(CartesianPos{100, 200, 50});  // do dung 1 vi tri co dinh
        }

        KalmanState finalState = kf.getState();

        testsRun++;
        bool pass = std::fabs(finalState.velocity.x) < 2.0f &&
                    std::fabs(finalState.velocity.y) < 2.0f &&
                    std::fabs(finalState.velocity.z) < 2.0f;

        printf("Test 2 (muc tieu dung yen, van toc phai ~0): vx=%.2f vy=%.2f vz=%.2f [%s]\n",
               finalState.velocity.x, finalState.velocity.y, finalState.velocity.z,
               pass ? "PASS" : "FAIL");
        if (pass) testsPassed++;
    }

    printf("\n=== %d/%d tests passed ===\n", testsPassed, testsRun);
    return (testsPassed == testsRun) ? 0 : 1;
}
