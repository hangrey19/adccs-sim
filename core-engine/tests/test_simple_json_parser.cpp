#include "SimpleJsonParser.h"
#include <cassert>
#include <cstdio>

int main() {
    int testsRun = 0;
    int testsPassed = 0;

    // Test 1: JSON giong het config.json that cua project
    {
        std::string json = R"({
  "udp_port": 9999,
  "stale_timeout_ms": 2000,
  "stale_check_interval_ms": 500,
  "log_file_path": "adccs_core.log",
  "min_log_level": "INFO"
})";
        auto values = SimpleJsonParser::parseString(json);

        testsRun++;
        bool pass = values["udp_port"] == "9999" &&
                    values["stale_timeout_ms"] == "2000" &&
                    values["stale_check_interval_ms"] == "500" &&
                    values["log_file_path"] == "adccs_core.log" &&
                    values["min_log_level"] == "INFO" &&
                    values.size() == 5;
        printf("Test 1 (config.json thuc te): %s\n", pass ? "PASS" : "FAIL");
        if (pass) testsPassed++;
    }

    // Test 2: JSON tren 1 dong, khong xuong dong (test khong phu thuoc format dep)
    {
        std::string json = R"({"port": 1234, "name": "test"})";
        auto values = SimpleJsonParser::parseString(json);

        testsRun++;
        bool pass = values["port"] == "1234" && values["name"] == "test";
        printf("Test 2 (JSON 1 dong): %s\n", pass ? "PASS" : "FAIL");
        if (pass) testsPassed++;
    }

    // Test 3: JSON rong {} -> map rong nhung khong crash
    {
        std::string json = "{}";
        auto values = SimpleJsonParser::parseString(json);

        testsRun++;
        bool pass = values.empty();
        printf("Test 3 (JSON rong {}): %s\n", pass ? "PASS" : "FAIL");
        if (pass) testsPassed++;
    }

    // Test 4: Input khong hop le (khong phai JSON) -> map rong, khong crash
    {
        std::string json = "day khong phai JSON";
        auto values = SimpleJsonParser::parseString(json);

        testsRun++;
        bool pass = values.empty();
        printf("Test 4 (input khong hop le): %s\n", pass ? "PASS" : "FAIL");
        if (pass) testsPassed++;
    }

    // Test 5: Chi 1 field duy nhat (truong hop bien - khong co dau phay nao ca)
    {
        std::string json = R"({"only_field": "value"})";
        auto values = SimpleJsonParser::parseString(json);

        testsRun++;
        bool pass = values.size() == 1 && values["only_field"] == "value";
        printf("Test 5 (1 field duy nhat): %s\n", pass ? "PASS" : "FAIL");
        if (pass) testsPassed++;
    }

    printf("\n=== %d/%d tests passed ===\n", testsPassed, testsRun);
    return (testsPassed == testsRun) ? 0 : 1;
}
