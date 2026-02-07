#ifndef JIKAN_ENDPOINTS_REVIEWS_ENDPOINT_HPP
#define JIKAN_ENDPOINTS_REVIEWS_ENDPOINT_HPP

#include "../http_client.hpp"
#include "../rate_limiter.hpp"
#include "../types/review.hpp"
#include "../types/common.hpp"
#include <memory>
#include <string>
#include <vector>

namespace jikan {

/**
 * @brief Review filter parameters
 */
struct ReviewParams {
    std::optional<int> page;
    std::optional<bool> preliminary;
    std::optional<bool> spoilers;
    
    QueryParams toQueryParams() const {
        QueryParams params;
        if (page) params["page"] = std::to_string(*page);
        if (preliminary) params["preliminary"] = *preliminary ? "true" : "false";
        if (spoilers) params["spoilers"] = *spoilers ? "true" : "false";
        return params;
    }
};

/**
 * @brief Reviews API endpoints (recent reviews)
 */
class ReviewsEndpoint {
public:
    ReviewsEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter);
    
    ApiResponse<std::vector<RecentAnimeReview>> getAnimeReviews(const ReviewParams& params = {});
    ApiResponse<std::vector<RecentMangaReview>> getMangaReviews(const ReviewParams& params = {});

private:
    std::shared_ptr<HttpClient> http_;
    std::shared_ptr<RateLimiter> limiter_;
    
    json fetchJson(const std::string& endpoint, const QueryParams& params = {});
};

} // namespace jikan

#endif // JIKAN_ENDPOINTS_REVIEWS_ENDPOINT_HPP
