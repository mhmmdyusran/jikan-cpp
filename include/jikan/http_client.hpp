#ifndef JIKAN_HTTP_CLIENT_HPP
#define JIKAN_HTTP_CLIENT_HPP

#include <string>
#include <map>
#include <memory>
#include <functional>

namespace jikan {

/**
 * @brief HTTP response container
 */
struct HttpResponse {
    int status_code = 0;
    std::string body;
    std::map<std::string, std::string> headers;
    
    bool isSuccess() const { return status_code >= 200 && status_code < 300; }
    bool isNotFound() const { return status_code == 404; }
    bool isRateLimited() const { return status_code == 429; }
    bool isServerError() const { return status_code >= 500; }
};

/**
 * @brief Query parameters for HTTP requests
 */
using QueryParams = std::map<std::string, std::string>;

/**
 * @brief HTTP client configuration
 */
struct HttpConfig {
    std::string base_url = "https://api.jikan.moe/v4";
    int timeout_seconds = 30;
    std::string user_agent = "jikan-cpp/1.0";
    bool verify_ssl = true;
};

/**
 * @brief HTTP client for making API requests
 */
class HttpClient {
public:
    /**
     * @brief Construct HTTP client with configuration
     */
    explicit HttpClient(const HttpConfig& config = HttpConfig{});
    
    ~HttpClient();
    
    // Disable copy
    HttpClient(const HttpClient&) = delete;
    HttpClient& operator=(const HttpClient&) = delete;
    
    // Enable move
    HttpClient(HttpClient&&) noexcept;
    HttpClient& operator=(HttpClient&&) noexcept;
    
    /**
     * @brief Perform GET request
     * @param endpoint API endpoint (e.g., "/anime/1")
     * @param params Query parameters
     * @return HTTP response
     */
    HttpResponse get(const std::string& endpoint, const QueryParams& params = {});
    
    /**
     * @brief Build full URL with query parameters
     */
    std::string buildUrl(const std::string& endpoint, const QueryParams& params = {}) const;
    
    /**
     * @brief Get current configuration
     */
    const HttpConfig& getConfig() const { return config_; }
    
    /**
     * @brief Update configuration
     */
    void setConfig(const HttpConfig& config) { config_ = config; }

private:
    class Impl;
    std::unique_ptr<Impl> impl_;
    HttpConfig config_;
};

} // namespace jikan

#endif // JIKAN_HTTP_CLIENT_HPP
