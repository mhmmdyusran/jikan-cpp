#ifndef JIKAN_ENDPOINTS_CLUBS_ENDPOINT_HPP
#define JIKAN_ENDPOINTS_CLUBS_ENDPOINT_HPP

#include "../http_client.hpp"
#include "../rate_limiter.hpp"
#include "../types/club.hpp"
#include "../types/common.hpp"
#include <memory>
#include <string>
#include <vector>

namespace jikan {

/**
 * @brief Club search parameters
 */
struct ClubSearchParams {
    std::optional<int> page;
    std::optional<int> limit;
    std::optional<std::string> q;
    std::optional<std::string> type;       // public, private, secret
    std::optional<std::string> category;   // anime, manga, actors_and_artists, characters, cities_and_neighborhoods, companies, conventions, games, japan, music, other, schools
    std::optional<std::string> order_by;   // mal_id, name, members_count, created
    std::optional<std::string> sort;
    std::optional<std::string> letter;
    
    QueryParams toQueryParams() const {
        QueryParams params;
        if (page) params["page"] = std::to_string(*page);
        if (limit) params["limit"] = std::to_string(*limit);
        if (q) params["q"] = *q;
        if (type) params["type"] = *type;
        if (category) params["category"] = *category;
        if (order_by) params["order_by"] = *order_by;
        if (sort) params["sort"] = *sort;
        if (letter) params["letter"] = *letter;
        return params;
    }
};

/**
 * @brief Clubs API endpoints
 */
class ClubsEndpoint {
public:
    ClubsEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter);
    
    Club getById(int id);
    ApiResponse<std::vector<ClubMember>> getMembers(int id, int page = 1);
    std::vector<ClubStaff> getStaff(int id);
    std::vector<ClubRelation> getRelations(int id);
    ApiResponse<std::vector<Club>> search(const ClubSearchParams& params = {});

private:
    std::shared_ptr<HttpClient> http_;
    std::shared_ptr<RateLimiter> limiter_;
    
    json fetchJson(const std::string& endpoint, const QueryParams& params = {});
};

} // namespace jikan

#endif // JIKAN_ENDPOINTS_CLUBS_ENDPOINT_HPP
