#pragma once

#include <cstdlib>
#include <functional>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

namespace test {

struct Case {
    std::string name;
    std::function<void()> function;
};

inline std::vector<Case>& cases() {
    static std::vector<Case> cases;
    return cases;
}

inline int& failures() {
    static int failures = 0;
    return failures;
}

inline int& checks() {
    static int checks = 0;
    return checks;
}

inline void add(std::string suite, std::string name, std::function<void()> function) {
    cases().push_back({std::move(suite) + " / " + std::move(name), std::move(function)});
}

inline int runAll() {
    for (const Case& current : cases()) {
        const int before = failures();
        std::cout << "[ RUN      ] " << current.name << std::endl;
        try {
            current.function();
        } catch (const std::exception& error) {
            std::cout << "  EXCEPTION: " << error.what() << std::endl;
            ++failures();
        } catch (...) {
            std::cout << "  UNKNOWN EXCEPTION" << std::endl;
            ++failures();
        }
        std::cout << (failures() == before ? "[  OK      ] " : "[  FAILED  ] ") << current.name << std::endl;
    }

    std::cout << "\n" << cases().size() << " cases, " << checks() << " checks, "
              << failures() << " failure(s)" << std::endl;
    const bool passed = failures() == 0;
    std::cout << (passed ? "PASSED" : "FAILED") << std::endl;
    return passed ? 0 : 1;
}

} // namespace test

#define CHECK(condition)                                                     \
    do {                                                                     \
        ++::test::checks();                                                   \
        if (!(condition)) {                                                   \
            std::cerr << "  CHECK failed at " << __FILE__ << ":" << __LINE__  \
                      << ": " #condition "\n";                                \
            ++::test::failures();                                             \
        }                                                                    \
    } while (false)

#define CHECK_EQ(actual, expected)                                            \
    do {                                                                     \
        ++::test::checks();                                                   \
        const auto actualValue = (actual);                                    \
        const auto expectedValue = (expected);                                \
        if (!(actualValue == expectedValue)) {                                \
            std::cerr << "  CHECK_EQ failed at " << __FILE__ << ":" << __LINE__ \
                      << ": " #actual " == " #expected "\n";                  \
            ++::test::failures();                                             \
        }                                                                    \
    } while (false)