#ifndef JIKAN_ENDPOINTS_TOP_ENDPOINT_HPP
#define JIKAN_ENDPOINTS_TOP_ENDPOINT_HPP

#include "../http_client.hpp"
#include "../rate_limiter.hpp"
#include "../types/anime.hpp"
#include "../types/manga.hpp"
#include "../types/character.hpp"
#include "../types/person.hpp"
#include "../types/review.hpp"
#include "../types/common.hpp"
#include <memory>
#include <string>
#include <vector>

namespace jikan {

/**
 * @brief Top anime filter parameters
 */
struct TopAnimeParams {
    std::optional<std::string> type;       // tv, movie, ova, special, ona, music
    std::optional<std::string> filter;     // airing, upcoming, bypopularity, favorite
    std::optional<std::string> rating;     // g, pg, pg13, r17, r, rx
    std::optional<bool> sfw;
    std::optional<int> page;
    std::optional<int> limit;
    
    QueryParams toQueryParams() const {
        QueryParams params;
        if (type) params["type"] = *type;
        if (filter) params["filter"] = *filter;
        if (rating) params["rating"] = *rating;
        if (sfw) params["sfw"] = *sfw ? "true" : "false";
        if (page) params["page"] = std::to_string(*page);
        if (limit) params["limit"] = std::to_string(*limit);
        return params;
    }
};

/**
 * @brief Top manga filter parameters
 */
struct TopMangaParams {
    std::optional<std::string> type;       // manga, novel, lightnovel, oneshot, doujin, manhwa, manhua
    std::optional<std::string> filter;     // publishing, upcoming, bypopularity, favorite
    std::optional<int> page;
    std::optional<int> limit;
    
    QueryParams toQueryParams() const {
        QueryParams params;
        if (type) params["type"] = *type;
        if (filter) params["filter"] = *filter;
        if (page) params["page"] = std::to_string(*page);
        if (limit) params["limit"] = std::to_string(*limit);
        return params;
    }
};

/**
 * @brief Top list parameters
 */
struct TopParams {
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
 * @brief Top Ranking API endpoints
 */
class TopEndpoint {
public:
    TopEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter);
    
    ApiResponse<std::vector<Anime>> getTopAnime(const TopAnimeParams& params = {});
    ApiResponse<std::vector<Manga>> getTopManga(const TopMangaParams& params = {});
    ApiResponse<std::vector<Person>> getTopPeople(const TopParams& params = {});
    ApiResponse<std::vector<Character>> getTopCharacters(const TopParams& params = {});
    ApiResponse<std::vector<RecentAnimeReview>> getTopReviews(const TopParams& params = {});

private:
    std::shared_ptr<HttpClient> http_;
    std::shared_ptr<RateLimiter> limiter_;
    
    json fetchJson(const std::string& endpoint, const QueryParams& params = {});
};

} // namespace jikan

#endif // JIKAN_ENDPOINTS_TOP_ENDPOINT_HPP
