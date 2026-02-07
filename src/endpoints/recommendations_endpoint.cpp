#include "jikan/endpoints/recommendations_endpoint.hpp"
#include "jikan/exceptions.hpp"

namespace jikan {

RecommendationsEndpoint::RecommendationsEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter)
    : http_(std::move(http)), limiter_(std::move(limiter)) {}

json RecommendationsEndpoint::fetchJson(const std::string& endpoint, const QueryParams& params) {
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

ApiResponse<std::vector<RecentAnimeRecommendation>> RecommendationsEndpoint::getAnimeRecommendations(const RecommendationParams& params) {
    auto j = fetchJson("/recommendations/anime", params.toQueryParams());
    return j.get<ApiResponse<std::vector<RecentAnimeRecommendation>>>();
}

ApiResponse<std::vector<RecentMangaRecommendation>> RecommendationsEndpoint::getMangaRecommendations(const RecommendationParams& params) {
    auto j = fetchJson("/recommendations/manga", params.toQueryParams());
    return j.get<ApiResponse<std::vector<RecentMangaRecommendation>>>();
}

} // namespace jikan
