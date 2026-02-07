#ifndef JIKAN_EXCEPTIONS_HPP
#define JIKAN_EXCEPTIONS_HPP

#include <stdexcept>
#include <string>

namespace jikan {

/**
 * @brief Base exception for all Jikan API errors
 */
class JikanException : public std::runtime_error {
public:
    explicit JikanException(const std::string& message)
        : std::runtime_error(message) {}
    
    explicit JikanException(const char* message)
        : std::runtime_error(message) {}
};

/**
 * @brief Exception thrown when a resource is not found (HTTP 404)
 */
class NotFoundException : public JikanException {
public:
    explicit NotFoundException(const std::string& message)
        : JikanException("Not Found: " + message) {}
    
    explicit NotFoundException(int id, const std::string& resource = "Resource")
        : JikanException(resource + " with ID " + std::to_string(id) + " not found") {}
};

/**
 * @brief Exception thrown when rate limit is exceeded (HTTP 429)
 */
class RateLimitException : public JikanException {
public:
    explicit RateLimitException(const std::string& message = "Rate limit exceeded")
        : JikanException(message) {}
    
    RateLimitException(int retry_after)
        : JikanException("Rate limit exceeded. Retry after " + std::to_string(retry_after) + " seconds"),
          retry_after_(retry_after) {}
    
    int getRetryAfter() const { return retry_after_; }

private:
    int retry_after_ = 0;
};

/**
 * @brief Exception thrown for general API errors (HTTP 4xx/5xx)
 */
class ApiException : public JikanException {
public:
    ApiException(int status_code, const std::string& message)
        : JikanException("API Error (" + std::to_string(status_code) + "): " + message),
          status_code_(status_code) {}
    
    int getStatusCode() const { return status_code_; }

private:
    int status_code_;
};

/**
 * @brief Exception thrown for network/connection errors
 */
class NetworkException : public JikanException {
public:
    explicit NetworkException(const std::string& message)
        : JikanException("Network Error: " + message) {}
};

/**
 * @brief Exception thrown for JSON parsing errors
 */
class ParseException : public JikanException {
public:
    explicit ParseException(const std::string& message)
        : JikanException("Parse Error: " + message) {}
};

/**
 * @brief Exception thrown for invalid parameters
 */
class InvalidParameterException : public JikanException {
public:
    explicit InvalidParameterException(const std::string& message)
        : JikanException("Invalid Parameter: " + message) {}
};

} // namespace jikan

#endif // JIKAN_EXCEPTIONS_HPP
