#ifndef JIKAN_RATE_LIMITER_HPP
#define JIKAN_RATE_LIMITER_HPP

#include <chrono>
#include <mutex>
#include <condition_variable>

namespace jikan {

/**
 * @brief Token bucket rate limiter for API request throttling
 * 
 * Implements a token bucket algorithm to limit requests to the Jikan API.
 * Default configuration allows 3 requests per second as per Jikan's rate limits.
 */
class RateLimiter {
public:
    /**
     * @brief Construct a rate limiter
     * @param tokens_per_second Maximum requests per second
     * @param max_tokens Maximum burst capacity
     */
    explicit RateLimiter(double tokens_per_second = 3.0, double max_tokens = 3.0);
    
    /**
     * @brief Acquire a token, blocking if necessary
     * 
     * Blocks until a token is available. Use this for automatic rate limiting.
     */
    void acquire();
    
    /**
     * @brief Try to acquire a token without blocking
     * @return true if token was acquired, false otherwise
     */
    bool tryAcquire();
    
    /**
     * @brief Try to acquire a token with timeout
     * @param timeout Maximum time to wait
     * @return true if token was acquired within timeout
     */
    template<typename Rep, typename Period>
    bool tryAcquireFor(const std::chrono::duration<Rep, Period>& timeout);
    
    /**
     * @brief Get the current number of available tokens
     * @return Number of tokens (can be fractional)
     */
    double getAvailableTokens() const;
    
    /**
     * @brief Reset the rate limiter to full capacity
     */
    void reset();

private:
    void refillTokens();
    
    mutable std::mutex mutex_;
    std::condition_variable cv_;
    
    double tokens_per_second_;
    double max_tokens_;
    double current_tokens_;
    std::chrono::steady_clock::time_point last_refill_;
};

// Template implementation
template<typename Rep, typename Period>
bool RateLimiter::tryAcquireFor(const std::chrono::duration<Rep, Period>& timeout) {
    std::unique_lock<std::mutex> lock(mutex_);
    
    auto deadline = std::chrono::steady_clock::now() + timeout;
    
    while (true) {
        refillTokens();
        
        if (current_tokens_ >= 1.0) {
            current_tokens_ -= 1.0;
            return true;
        }
        
        // Calculate wait time for next token
        double tokens_needed = 1.0 - current_tokens_;
        auto wait_time = std::chrono::duration<double>(tokens_needed / tokens_per_second_);
        auto wait_until = std::chrono::steady_clock::now() + 
            std::chrono::duration_cast<std::chrono::milliseconds>(wait_time);
        
        if (wait_until > deadline) {
            // Would exceed timeout
            if (cv_.wait_until(lock, deadline) == std::cv_status::timeout) {
                refillTokens();
                if (current_tokens_ >= 1.0) {
                    current_tokens_ -= 1.0;
                    return true;
                }
                return false;
            }
        } else {
            cv_.wait_until(lock, wait_until);
        }
    }
}

} // namespace jikan

#endif // JIKAN_RATE_LIMITER_HPP
