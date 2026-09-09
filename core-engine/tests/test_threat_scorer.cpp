#include "ThreatScorer.h"
#include <cstdio>

int main() {
    int testsRun = 0, testsPassed = 0;
    ThreatScorer scorer;  // nguong mac dinh: HIGH<3000m, MEDIUM<8000m

    // Test 1: gan + dang tien lai -> HIGH
    {
        CartesianPos pos{2000, 0, 0};
        CartesianPos vel{-100, 0, 0};
        auto a = scorer.assess(pos, vel);
        testsRun++;
        bool pass = a.level == ThreatLevel::HIGH && a.closingSpeed_ms > 0;
        printf("Test 1 (gan + tien lai -> HIGH): %s\n", pass ? "PASS" : "FAIL");
        if (pass) testsPassed++;
    }

    // Test 2: gan nhung dang RA XA -> LOW (khong con la moi de doa)
    {
        CartesianPos pos{2000, 0, 0};
        CartesianPos vel{100, 0, 0};
        auto a = scorer.assess(pos, vel);
        testsRun++;
        bool pass = a.level == ThreatLevel::LOW && a.closingSpeed_ms < 0;
        printf("Test 2 (gan + ra xa -> LOW): %s\n", pass ? "PASS" : "FAIL");
        if (pass) testsPassed++;
    }

    // Test 3: khoang cach trung binh (5000m) + tien lai -> MEDIUM
    {
        CartesianPos pos{5000, 0, 0};
        CartesianPos vel{-50, 0, 0};
        auto a = scorer.assess(pos, vel);
        testsRun++;
        bool pass = a.level == ThreatLevel::MEDIUM;
        printf("Test 3 (trung binh + tien lai -> MEDIUM): %s\n", pass ? "PASS" : "FAIL");
        if (pass) testsPassed++;
    }

    // Test 4: rat xa (10000m) + tien lai -> van LOW (qua nguong)
    {
        CartesianPos pos{10000, 0, 0};
        CartesianPos vel{-50, 0, 0};
        auto a = scorer.assess(pos, vel);
        testsRun++;
        bool pass = a.level == ThreatLevel::LOW;
        printf("Test 4 (rat xa -> LOW): %s\n", pass ? "PASS" : "FAIL");
        if (pass) testsPassed++;
    }

    // Test 5: dung yen (van toc = 0) -> LOW, khong crash chia cho 0
    {
        CartesianPos pos{1000, 0, 0};
        CartesianPos vel{0, 0, 0};
        auto a = scorer.assess(pos, vel);
        testsRun++;
        bool pass = a.level == ThreatLevel::LOW;
        printf("Test 5 (dung yen -> LOW, khong crash): %s\n", pass ? "PASS" : "FAIL");
        if (pass) testsPassed++;
    }

    printf("\n=== %d/%d tests passed ===\n", testsPassed, testsRun);
    return (testsPassed == testsRun) ? 0 : 1;
}
