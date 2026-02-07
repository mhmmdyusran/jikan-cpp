#include "jikan/rate_limiter.hpp"
#include <algorithm>

namespace jikan {

RateLimiter::RateLimiter(double tokens_per_second, double max_tokens)
    : tokens_per_second_(tokens_per_second)
    , max_tokens_(max_tokens)
    , current_tokens_(max_tokens)
    , last_refill_(std::chrono::steady_clock::now()) {}

void RateLimiter::refillTokens() {
    auto now = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration<double>(now - last_refill_).count();
    
    current_tokens_ = std::min(max_tokens_, current_tokens_ + elapsed * tokens_per_second_);
    last_refill_ = now;
}

void RateLimiter::acquire() {
    std::unique_lock<std::mutex> lock(mutex_);
    
    while (true) {
        refillTokens();
        
        if (current_tokens_ >= 1.0) {
            current_tokens_ -= 1.0;
            return;
        }
        
        // Calculate wait time for next token
        double tokens_needed = 1.0 - current_tokens_;
        auto wait_time = std::chrono::duration<double>(tokens_needed / tokens_per_second_);
        
        cv_.wait_for(lock, std::chrono::duration_cast<std::chrono::milliseconds>(wait_time));
    }
}

bool RateLimiter::tryAcquire() {
    std::lock_guard<std::mutex> lock(mutex_);
    
    refillTokens();
    
    if (current_tokens_ >= 1.0) {
        current_tokens_ -= 1.0;
        return true;
    }
    
    return false;
}

double RateLimiter::getAvailableTokens() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return current_tokens_;
}

void RateLimiter::reset() {
    std::lock_guard<std::mutex> lock(mutex_);
    current_tokens_ = max_tokens_;
    last_refill_ = std::chrono::steady_clock::now();
}

} // namespace jikan
