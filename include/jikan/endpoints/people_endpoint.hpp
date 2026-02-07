#ifndef JIKAN_ENDPOINTS_PEOPLE_ENDPOINT_HPP
#define JIKAN_ENDPOINTS_PEOPLE_ENDPOINT_HPP

#include "../http_client.hpp"
#include "../rate_limiter.hpp"
#include "../types/person.hpp"
#include "../types/common.hpp"
#include <memory>
#include <string>
#include <vector>

namespace jikan {

/**
 * @brief Search parameters for people
 */
struct PeopleSearchParams {
    std::optional<std::string> q;
    std::optional<int> page;
    std::optional<int> limit;
    std::optional<std::string> order_by;   // mal_id, name, birthday, favorites
    std::optional<std::string> sort;
    std::optional<std::string> letter;
    
    QueryParams toQueryParams() const {
        QueryParams params;
        if (q) params["q"] = *q;
        if (page) params["page"] = std::to_string(*page);
        if (limit) params["limit"] = std::to_string(*limit);
        if (order_by) params["order_by"] = *order_by;
        if (sort) params["sort"] = *sort;
        if (letter) params["letter"] = *letter;
        return params;
    }
};

/**
 * @brief People API endpoints (voice actors, staff)
 */
class PeopleEndpoint {
public:
    PeopleEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter);
    
    // Main endpoints
    Person getById(int id);
    Person getFullById(int id);
    
    // Sub-endpoints
    std::vector<PersonAnimeRole> getAnime(int id);
    std::vector<PersonVoiceRole> getVoices(int id);
    std::vector<PersonMangaRole> getManga(int id);
    std::vector<PersonPicture> getPictures(int id);
    
    // Search
    ApiResponse<std::vector<Person>> search(const PeopleSearchParams& params = {});

private:
    std::shared_ptr<HttpClient> http_;
    std::shared_ptr<RateLimiter> limiter_;
    
    json fetchJson(const std::string& endpoint, const QueryParams& params = {});
};

} // namespace jikan

#endif // JIKAN_ENDPOINTS_PEOPLE_ENDPOINT_HPP
