#ifndef JIKAN_ENDPOINTS_RECOMMENDATIONS_ENDPOINT_HPP
#define JIKAN_ENDPOINTS_RECOMMENDATIONS_ENDPOINT_HPP

#include "../http_client.hpp"
#include "../rate_limiter.hpp"
#include "../types/recommendation.hpp"
#include "../types/common.hpp"
#include <memory>
#include <string>
#include <vector>

namespace jikan {

/**
 * @brief Recommendation filter parameters
 */
struct RecommendationParams {
    std::optional<int> page;
    
    QueryParams toQueryParams() const {
        QueryParams params;
        if (page) params["page"] = std::to_string(*page);
        return params;
    }
};

/**
 * @brief Recommendations API endpoints (recent recommendations)
 */
class RecommendationsEndpoint {
public:
    RecommendationsEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter);
    
    ApiResponse<std::vector<RecentAnimeRecommendation>> getAnimeRecommendations(const RecommendationParams& params = {});
    ApiResponse<std::vector<RecentMangaRecommendation>> getMangaRecommendations(const RecommendationParams& params = {});

private:
    std::shared_ptr<HttpClient> http_;
    std::shared_ptr<RateLimiter> limiter_;
    
    json fetchJson(const std::string& endpoint, const QueryParams& params = {});
};

} // namespace jikan

#endif // JIKAN_ENDPOINTS_RECOMMENDATIONS_ENDPOINT_HPP
