// test_framework.hpp - a very small test helper (no external library needed).
//
//   TEST(name) { CHECK(1 + 1 == 2); CHECK_THROWS(f(), SomeError); }
//   int main() { return run_all_tests(); }
#pragma once

#include <functional>
#include <iostream>
#include <string>
#include <vector>

namespace test {

struct TestCase {
    std::string name;
    std::function<void()> body;
};

inline std::vector<TestCase>& registry() {
    static std::vector<TestCase> tests;
    return tests;
}

inline int& failures() {
    static int count = 0;
    return count;
}

struct Registrar {
    Registrar(const std::string& name, std::function<void()> body) {
        registry().push_back({name, std::move(body)});
    }
};

inline void report_failure(const char* file, int line, const std::string& what) {
    std::cerr << "    FAILED at " << file << ":" << line << ": " << what << '\n';
    ++failures();
}

inline int run_all_tests() {
    int failed_tests = 0;
    for (const TestCase& tc : registry()) {
        const int before = failures();
        try {
            tc.body();
        } catch (const std::exception& e) {
            std::cerr << "    unexpected exception: " << e.what() << '\n';
            ++failures();
        }
        const bool ok = failures() == before;
        std::cout << (ok ? "[ PASS ] " : "[ FAIL ] ") << tc.name << '\n';
        if (!ok) {
            ++failed_tests;
        }
    }
    std::cout << registry().size() - failed_tests << "/" << registry().size()
              << " tests passed\n";
    return failed_tests == 0 ? 0 : 1;
}

}  // namespace test

#define TEST(name)                                                  \
    static void name();                                             \
    static const test::Registrar registrar_##name(#name, name);     \
    static void name()

#define CHECK(condition)                                                    \
    do {                                                                    \
        if (!(condition)) test::report_failure(__FILE__, __LINE__, #condition); \
    } while (0)

#define CHECK_THROWS(expression, ExceptionType)                                  \
    do {                                                                         \
        bool thrown = false;                                                     \
        try {                                                                    \
            expression;                                                          \
        } catch (const ExceptionType&) {                                         \
            thrown = true;                                                       \
        }                                                                        \
        if (!thrown)                                                             \
            test::report_failure(__FILE__, __LINE__,                             \
                                 #expression " did not throw " #ExceptionType);  \
    } while (0)
