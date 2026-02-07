#include "jikan/endpoints/watch_endpoint.hpp"
#include "jikan/exceptions.hpp"

namespace jikan {

WatchEndpoint::WatchEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter)
    : http_(std::move(http)), limiter_(std::move(limiter)) {}

json WatchEndpoint::fetchJson(const std::string& endpoint, const QueryParams& params) {
    limiter_->acquire();
    
    auto response = http_->get(endpoint, params);
    
    if (response.isRateLimited()) {
        throw RateLimitException();
    }
    if (!response.isSuccess()) {
        throw ApiException(response.status_code, response.body);
    }
    
    try {
        return json::parse(response.body);
    } catch (const json::parse_error& e) {
        throw ParseException(e.what());
    }
}

ApiResponse<std::vector<WatchEpisode>> WatchEndpoint::getRecentEpisodes(const WatchParams& params) {
    auto j = fetchJson("/watch/episodes", params.toQueryParams());
    return j.get<ApiResponse<std::vector<WatchEpisode>>>();
}

ApiResponse<std::vector<WatchEpisode>> WatchEndpoint::getPopularEpisodes(const WatchParams& params) {
    auto j = fetchJson("/watch/episodes/popular", params.toQueryParams());
    return j.get<ApiResponse<std::vector<WatchEpisode>>>();
}

ApiResponse<std::vector<WatchPromo>> WatchEndpoint::getRecentPromos(const WatchParams& params) {
    auto j = fetchJson("/watch/promos", params.toQueryParams());
    return j.get<ApiResponse<std::vector<WatchPromo>>>();
}

ApiResponse<std::vector<WatchPromo>> WatchEndpoint::getPopularPromos(const WatchParams& params) {
    auto j = fetchJson("/watch/promos/popular", params.toQueryParams());
    return j.get<ApiResponse<std::vector<WatchPromo>>>();
}

} // namespace jikan
