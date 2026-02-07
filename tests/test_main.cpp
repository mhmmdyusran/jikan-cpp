/**
 * @file test_main.cpp
 * @brief Main entry point for unit tests
 * 
 * Simple test framework for jikan-cpp library
 */

#include <iostream>
#include <string>
#include <vector>
#include <functional>
#include <chrono>
#include <cmath>

// Minimal test framework
class TestRunner {
public:
    struct TestCase {
        std::string name;
        std::function<bool()> test;
    };
    
    static TestRunner& instance() {
        static TestRunner runner;
        return runner;
    }
    
    void addTest(const std::string& name, std::function<bool()> test) {
        tests_.push_back({name, test});
    }
    
    int runAll() {
        int passed = 0;
        int failed = 0;
        
        std::cout << "\n======================================\n";
        std::cout << "       Jikan C++ Library Tests       \n";
        std::cout << "======================================\n\n";
        
        for (const auto& test : tests_) {
            std::cout << "Running: " << test.name << "... ";
            try {
                if (test.test()) {
                    std::cout << "PASSED" << std::endl;
                    passed++;
                } else {
                    std::cout << "FAILED" << std::endl;
                    failed++;
                }
            } catch (const std::exception& e) {
                std::cout << "EXCEPTION: " << e.what() << std::endl;
                failed++;
            }
        }
        
        std::cout << "\n======================================\n";
        std::cout << "Results: " << passed << " passed, " << failed << " failed\n";
        std::cout << "======================================\n\n";
        
        return failed > 0 ? 1 : 0;
    }
    
private:
    std::vector<TestCase> tests_;
};

#define TEST(name) \
    static bool test_##name(); \
    static bool _reg_##name = (TestRunner::instance().addTest(#name, test_##name), true); \
    static bool test_##name()

#define ASSERT(expr) \
    if (!(expr)) { \
        std::cerr << "  Assertion failed: " #expr << std::endl; \
        return false; \
    }

#define ASSERT_EQ(a, b) \
    if ((a) != (b)) { \
        std::cerr << "  Expected: " << (b) << ", got: " << (a) << std::endl; \
        return false; \
    }

#define ASSERT_NEAR(a, b, eps) \
    if (std::abs((a) - (b)) > (eps)) { \
        std::cerr << "  Expected ~" << (b) << ", got: " << (a) << std::endl; \
        return false; \
    }

#define ASSERT_THROWS(expr, exception_type) \
    try { \
        expr; \
        std::cerr << "  Expected exception " #exception_type << std::endl; \
        return false; \
    } catch (const exception_type&) { \
        /* Expected */ \
    } catch (...) { \
        std::cerr << "  Wrong exception type thrown" << std::endl; \
        return false; \
    }

// Include test files
#include "test_rate_limiter.cpp"
#include "test_exceptions.cpp"
#include "test_json_parsing.cpp"

// Forward declaration for endpoint tests
int run_endpoint_tests();

int main() {
    // Run the main test runner
    int result = TestRunner::instance().runAll();
    
    // Run endpoint tests
    result += run_endpoint_tests();
    
    return result > 0 ? 1 : 0;
}

// Include endpoint tests (contains its own run_endpoint_tests function)
#include "test_endpoints.cpp"
