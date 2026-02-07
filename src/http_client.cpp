#include "jikan/http_client.hpp"
#include "jikan/exceptions.hpp"
#include <curl/curl.h>
#include <sstream>

namespace jikan {

// Write callback for CURL
static size_t writeCallback(char* ptr, size_t size, size_t nmemb, std::string* data) {
    size_t totalSize = size * nmemb;
    data->append(ptr, totalSize);
    return totalSize;
}

// Header callback for CURL
static size_t headerCallback(char* buffer, size_t size, size_t nitems, 
                              std::map<std::string, std::string>* headers) {
    size_t totalSize = size * nitems;
    std::string header(buffer, totalSize);
    
    auto colonPos = header.find(':');
    if (colonPos != std::string::npos) {
        std::string key = header.substr(0, colonPos);
        std::string value = header.substr(colonPos + 1);
        
        // Trim whitespace
        while (!value.empty() && (value.front() == ' ' || value.front() == '\t')) {
            value.erase(0, 1);
        }
        while (!value.empty() && (value.back() == '\r' || value.back() == '\n')) {
            value.pop_back();
        }
        
        (*headers)[key] = value;
    }
    
    return totalSize;
}

class HttpClient::Impl {
public:
    Impl() {
        curl_global_init(CURL_GLOBAL_DEFAULT);
        curl_ = curl_easy_init();
    }
    
    ~Impl() {
        if (curl_) {
            curl_easy_cleanup(curl_);
        }
        curl_global_cleanup();
    }
    
    CURL* curl_ = nullptr;
};

HttpClient::HttpClient(const HttpConfig& config) 
    : impl_(std::make_unique<Impl>())
    , config_(config) {}

HttpClient::~HttpClient() = default;

HttpClient::HttpClient(HttpClient&&) noexcept = default;
HttpClient& HttpClient::operator=(HttpClient&&) noexcept = default;

std::string HttpClient::buildUrl(const std::string& endpoint, const QueryParams& params) const {
    std::ostringstream url;
    url << config_.base_url << endpoint;
    
    if (!params.empty()) {
        url << "?";
        bool first = true;
        for (const auto& [key, value] : params) {
            if (!first) url << "&";
            first = false;
            
            // URL encode the value
            char* encoded = curl_easy_escape(impl_->curl_, value.c_str(), static_cast<int>(value.length()));
            if (encoded) {
                url << key << "=" << encoded;
                curl_free(encoded);
            }
        }
    }
    
    return url.str();
}

HttpResponse HttpClient::get(const std::string& endpoint, const QueryParams& params) {
    HttpResponse response;
    
    if (!impl_->curl_) {
        throw NetworkException("Failed to initialize CURL");
    }
    
    std::string url = buildUrl(endpoint, params);
    std::string responseBody;
    std::map<std::string, std::string> responseHeaders;
    
    // Reset and configure CURL
    curl_easy_reset(impl_->curl_);
    
    curl_easy_setopt(impl_->curl_, CURLOPT_URL, url.c_str());
    curl_easy_setopt(impl_->curl_, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(impl_->curl_, CURLOPT_WRITEDATA, &responseBody);
    curl_easy_setopt(impl_->curl_, CURLOPT_HEADERFUNCTION, headerCallback);
    curl_easy_setopt(impl_->curl_, CURLOPT_HEADERDATA, &responseHeaders);
    curl_easy_setopt(impl_->curl_, CURLOPT_TIMEOUT, config_.timeout_seconds);
    curl_easy_setopt(impl_->curl_, CURLOPT_USERAGENT, config_.user_agent.c_str());
    curl_easy_setopt(impl_->curl_, CURLOPT_FOLLOWLOCATION, 1L);
    
    if (!config_.verify_ssl) {
        curl_easy_setopt(impl_->curl_, CURLOPT_SSL_VERIFYPEER, 0L);
        curl_easy_setopt(impl_->curl_, CURLOPT_SSL_VERIFYHOST, 0L);
    }
    
    // Perform request
    CURLcode res = curl_easy_perform(impl_->curl_);
    
    if (res != CURLE_OK) {
        throw NetworkException(curl_easy_strerror(res));
    }
    
    // Get response code
    long httpCode = 0;
    curl_easy_getinfo(impl_->curl_, CURLINFO_RESPONSE_CODE, &httpCode);
    
    response.status_code = static_cast<int>(httpCode);
    response.body = std::move(responseBody);
    response.headers = std::move(responseHeaders);
    
    return response;
}

} // namespace jikan
