#include "jikan/endpoints/top_endpoint.hpp"
#include "jikan/exceptions.hpp"

namespace jikan {

TopEndpoint::TopEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter)
    : http_(std::move(http)), limiter_(std::move(limiter)) {}

json TopEndpoint::fetchJson(const std::string& endpoint, const QueryParams& params) {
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

ApiResponse<std::vector<Anime>> TopEndpoint::getTopAnime(const TopAnimeParams& params) {
    auto j = fetchJson("/top/anime", params.toQueryParams());
    return j.get<ApiResponse<std::vector<Anime>>>();
}

ApiResponse<std::vector<Manga>> TopEndpoint::getTopManga(const TopMangaParams& params) {
    auto j = fetchJson("/top/manga", params.toQueryParams());
    return j.get<ApiResponse<std::vector<Manga>>>();
}

ApiResponse<std::vector<Person>> TopEndpoint::getTopPeople(const TopParams& params) {
    auto j = fetchJson("/top/people", params.toQueryParams());
    return j.get<ApiResponse<std::vector<Person>>>();
}

ApiResponse<std::vector<Character>> TopEndpoint::getTopCharacters(const TopParams& params) {
    auto j = fetchJson("/top/characters", params.toQueryParams());
    return j.get<ApiResponse<std::vector<Character>>>();
}

ApiResponse<std::vector<RecentAnimeReview>> TopEndpoint::getTopReviews(const TopParams& params) {
    auto j = fetchJson("/top/reviews", params.toQueryParams());
    return j.get<ApiResponse<std::vector<RecentAnimeReview>>>();
}

} // namespace jikan
