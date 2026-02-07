#include "jikan/endpoints/reviews_endpoint.hpp"
#include "jikan/exceptions.hpp"

namespace jikan {

ReviewsEndpoint::ReviewsEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter)
    : http_(std::move(http)), limiter_(std::move(limiter)) {}

json ReviewsEndpoint::fetchJson(const std::string& endpoint, const QueryParams& params) {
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

ApiResponse<std::vector<RecentAnimeReview>> ReviewsEndpoint::getAnimeReviews(const ReviewParams& params) {
    auto j = fetchJson("/reviews/anime", params.toQueryParams());
    return j.get<ApiResponse<std::vector<RecentAnimeReview>>>();
}

ApiResponse<std::vector<RecentMangaReview>> ReviewsEndpoint::getMangaReviews(const ReviewParams& params) {
    auto j = fetchJson("/reviews/manga", params.toQueryParams());
    return j.get<ApiResponse<std::vector<RecentMangaReview>>>();
}

} // namespace jikan
