#ifndef JIKAN_ENDPOINTS_SEASONS_ENDPOINT_HPP
#define JIKAN_ENDPOINTS_SEASONS_ENDPOINT_HPP

#include "../http_client.hpp"
#include "../rate_limiter.hpp"
#include "../types/anime.hpp"
#include "../types/schedule.hpp"
#include "../types/common.hpp"
#include <memory>
#include <string>
#include <vector>

namespace jikan {

/**
 * @brief Season filter parameters
 */
struct SeasonParams {
    std::optional<std::string> filter;     // tv, movie, ova, special, ona, music
    std::optional<bool> sfw;
    std::optional<bool> unapproved;
    std::optional<int> page;
    std::optional<int> limit;
    
    QueryParams toQueryParams() const {
        QueryParams params;
        if (filter) params["filter"] = *filter;
        if (sfw) params["sfw"] = *sfw ? "true" : "false";
        if (unapproved) params["unapproved"] = *unapproved ? "true" : "false";
        if (page) params["page"] = std::to_string(*page);
        if (limit) params["limit"] = std::to_string(*limit);
        return params;
    }
};

/**
 * @brief Seasons API endpoints
 */
class SeasonsEndpoint {
public:
    SeasonsEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter);
    
    // Get current season anime
    ApiResponse<std::vector<Anime>> getNow(const SeasonParams& params = {});
    
    // Get specific season anime (year: 2000-current, season: winter, spring, summer, fall)
    ApiResponse<std::vector<Anime>> getSeason(int year, const std::string& season, const SeasonParams& params = {});
    
    // Get upcoming season anime
    ApiResponse<std::vector<Anime>> getUpcoming(const SeasonParams& params = {});
    
    // Get list of available seasons
    std::vector<Season> getArchive();

private:
    std::shared_ptr<HttpClient> http_;
    std::shared_ptr<RateLimiter> limiter_;
    
    json fetchJson(const std::string& endpoint, const QueryParams& params = {});
};

} // namespace jikan

#endif // JIKAN_ENDPOINTS_SEASONS_ENDPOINT_HPP
