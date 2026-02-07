#ifndef JIKAN_ENDPOINTS_WATCH_ENDPOINT_HPP
#define JIKAN_ENDPOINTS_WATCH_ENDPOINT_HPP

#include "../http_client.hpp"
#include "../rate_limiter.hpp"
#include "../types/schedule.hpp"
#include "../types/common.hpp"
#include <memory>
#include <string>
#include <vector>

namespace jikan {

/**
 * @brief Watch filter parameters
 */
struct WatchParams {
    std::optional<int> page;
    std::optional<int> limit;
    
    QueryParams toQueryParams() const {
        QueryParams params;
        if (page) params["page"] = std::to_string(*page);
        if (limit) params["limit"] = std::to_string(*limit);
        return params;
    }
};

/**
 * @brief Watch API endpoints (recent episodes and promos)
 */
class WatchEndpoint {
public:
    WatchEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter);
    
    // Recent episode releases
    ApiResponse<std::vector<WatchEpisode>> getRecentEpisodes(const WatchParams& params = {});
    ApiResponse<std::vector<WatchEpisode>> getPopularEpisodes(const WatchParams& params = {});
    
    // Recent promos (trailers)
    ApiResponse<std::vector<WatchPromo>> getRecentPromos(const WatchParams& params = {});
    ApiResponse<std::vector<WatchPromo>> getPopularPromos(const WatchParams& params = {});

private:
    std::shared_ptr<HttpClient> http_;
    std::shared_ptr<RateLimiter> limiter_;
    
    json fetchJson(const std::string& endpoint, const QueryParams& params = {});
};

} // namespace jikan

#endif // JIKAN_ENDPOINTS_WATCH_ENDPOINT_HPP
