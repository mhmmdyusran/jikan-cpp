/**
 * @file test_rate_limiter.cpp
 * @brief Unit tests for RateLimiter class
 */

#include "jikan/rate_limiter.hpp"
#include <thread>
#include <atomic>

// Test basic acquire - should not block for first 3 requests
TEST(RateLimiter_BasicAcquire) {
    jikan::RateLimiter limiter(3.0, 3.0);
    
    auto start = std::chrono::steady_clock::now();
    
    // First 3 acquires should be instant
    limiter.acquire();
    limiter.acquire();
    limiter.acquire();
    
    auto elapsed = std::chrono::steady_clock::now() - start;
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(elapsed).count();
    
    // Should complete in less than 100ms
    ASSERT(ms < 100);
    
    return true;
}

// Test tryAcquire - should return false when no tokens available
TEST(RateLimiter_TryAcquire) {
    jikan::RateLimiter limiter(3.0, 3.0);
    
    // Drain all tokens
    ASSERT(limiter.tryAcquire());
    ASSERT(limiter.tryAcquire());
    ASSERT(limiter.tryAcquire());
    
    // Fourth should fail
    ASSERT(!limiter.tryAcquire());
    
    return true;
}

// Test that acquire blocks when no tokens available
TEST(RateLimiter_AcquireBlocks) {
    jikan::RateLimiter limiter(3.0, 3.0);
    
    // Drain all tokens
    limiter.acquire();
    limiter.acquire();
    limiter.acquire();
    
    auto start = std::chrono::steady_clock::now();
    limiter.acquire();  // This should block
    auto elapsed = std::chrono::steady_clock::now() - start;
    
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(elapsed).count();
    
    // Should have waited at least 300ms (for 1/3 of a second to refill)
    ASSERT(ms >= 250);  // Allow some tolerance
    
    return true;
}

// Test token refill over time
TEST(RateLimiter_TokenRefill) {
    jikan::RateLimiter limiter(3.0, 3.0);
    
    // Drain all tokens
    limiter.acquire();
    limiter.acquire();
    limiter.acquire();
    
    // Wait for tokens to refill
    std::this_thread::sleep_for(std::chrono::milliseconds(400));
    
    // Should have at least 1 token now
    ASSERT(limiter.tryAcquire());
    
    return true;
}

// Test reset functionality
TEST(RateLimiter_Reset) {
    jikan::RateLimiter limiter(3.0, 3.0);
    
    // Drain all tokens
    limiter.acquire();
    limiter.acquire();
    limiter.acquire();
    
    ASSERT(!limiter.tryAcquire());
    
    // Reset
    limiter.reset();
    
    // Should have full capacity again
    ASSERT(limiter.tryAcquire());
    ASSERT(limiter.tryAcquire());
    ASSERT(limiter.tryAcquire());
    
    return true;
}

// Test getAvailableTokens
TEST(RateLimiter_GetAvailableTokens) {
    jikan::RateLimiter limiter(3.0, 3.0);
    
    double available = limiter.getAvailableTokens();
    ASSERT_NEAR(available, 3.0, 0.1);
    
    limiter.acquire();
    available = limiter.getAvailableTokens();
    ASSERT_NEAR(available, 2.0, 0.1);
    
    return true;
}

// Test tryAcquireFor with timeout
TEST(RateLimiter_TryAcquireForSuccess) {
    jikan::RateLimiter limiter(3.0, 3.0);
    
    // Drain tokens
    limiter.acquire();
    limiter.acquire();
    limiter.acquire();
    
    // Should succeed with long enough timeout
    auto result = limiter.tryAcquireFor(std::chrono::seconds(1));
    ASSERT(result);
    
    return true;
}

// Test tryAcquireFor timeout failure
TEST(RateLimiter_TryAcquireForTimeout) {
    jikan::RateLimiter limiter(3.0, 3.0);
    
    // Drain tokens
    limiter.acquire();
    limiter.acquire();
    limiter.acquire();
    
    // Should fail with very short timeout
    auto result = limiter.tryAcquireFor(std::chrono::milliseconds(50));
    ASSERT(!result);
    
    return true;
}

// Test thread safety
TEST(RateLimiter_ThreadSafety) {
    jikan::RateLimiter limiter(10.0, 10.0);
    std::atomic<int> successCount{0};
    
    auto worker = [&]() {
        for (int i = 0; i < 5; i++) {
            if (limiter.tryAcquire()) {
                successCount++;
            }
        }
    };
    
    std::thread t1(worker);
    std::thread t2(worker);
    std::thread t3(worker);
    
    t1.join();
    t2.join();
    t3.join();
    
    // Should have acquired exactly 10 tokens total
    ASSERT_EQ(successCount.load(), 10);
    
    return true;
}
