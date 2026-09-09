#include "RingBuffer.h"
#include <cstdio>

int main() {
    int testsRun = 0, testsPassed = 0;

    // Test 1: push it hon capacity - chua day, at() phai dung thu tu
    {
        RingBuffer<int> rb(5);
        rb.push(10);
        rb.push(20);
        rb.push(30);

        testsRun++;
        bool pass = rb.size() == 3 && !rb.full() &&
                    rb.at(0) == 10 && rb.at(1) == 20 && rb.at(2) == 30 &&
                    rb.latest() == 30;
        printf("Test 1 (chua day, 3/5): %s\n", pass ? "PASS" : "FAIL");
        if (pass) testsPassed++;
    }

    // Test 2: push vua du capacity
    {
        RingBuffer<int> rb(3);
        rb.push(1);
        rb.push(2);
        rb.push(3);

        testsRun++;
        bool pass = rb.full() && rb.at(0) == 1 && rb.at(2) == 3;
        printf("Test 2 (vua day, 3/3): %s\n", pass ? "PASS" : "FAIL");
        if (pass) testsPassed++;
    }

    // Test 3: push VUOT capacity - phan tu cu nhat phai bi ghi de
    {
        RingBuffer<int> rb(3);
        rb.push(1);
        rb.push(2);
        rb.push(3);
        rb.push(4);  // 1 bi ghi de

        testsRun++;
        bool pass = rb.size() == 3 && rb.at(0) == 2 && rb.at(1) == 3 &&
                    rb.at(2) == 4 && rb.latest() == 4;
        printf("Test 3 (vuot capacity, ghi de cu nhat): %s\n", pass ? "PASS" : "FAIL");
        if (pass) testsPassed++;
    }

    // Test 4: push nhieu vong lap lien tiep (verify wrap-around nhieu lan, khong chi 1 lan)
    {
        RingBuffer<int> rb(4);
        for (int i = 1; i <= 10; ++i) {
            rb.push(i);
        }
        // Sau 10 lan push vao buffer size 4: con lai 7,8,9,10

        testsRun++;
        bool pass = rb.at(0) == 7 && rb.at(1) == 8 && rb.at(2) == 9 &&
                    rb.at(3) == 10 && rb.latest() == 10;
        printf("Test 4 (wrap-around nhieu lan): %s\n", pass ? "PASS" : "FAIL");
        if (pass) testsPassed++;
    }

    printf("\n=== %d/%d tests passed ===\n", testsPassed, testsRun);
    return (testsPassed == testsRun) ? 0 : 1;
}
