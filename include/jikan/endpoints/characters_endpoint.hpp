#ifndef JIKAN_ENDPOINTS_CHARACTERS_ENDPOINT_HPP
#define JIKAN_ENDPOINTS_CHARACTERS_ENDPOINT_HPP

#include "../http_client.hpp"
#include "../rate_limiter.hpp"
#include "../types/character.hpp"
#include "../types/common.hpp"
#include <memory>
#include <string>
#include <vector>

namespace jikan {

/**
 * @brief Search parameters for characters
 */
struct CharacterSearchParams {
    std::optional<std::string> q;
    std::optional<int> page;
    std::optional<int> limit;
    std::optional<std::string> order_by;   // mal_id, name, favorites
    std::optional<std::string> sort;       // asc, desc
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
 * @brief Characters API endpoints
 */
class CharactersEndpoint {
public:
    CharactersEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter);
    
    // Main endpoints
    Character getById(int id);
    Character getFullById(int id);
    
    // Sub-endpoints
    std::vector<CharacterAnimeAppearance> getAnime(int id);
    std::vector<CharacterMangaAppearance> getManga(int id);
    std::vector<CharacterVoice> getVoices(int id);
    std::vector<CharacterPicture> getPictures(int id);
    
    // Search
    ApiResponse<std::vector<Character>> search(const CharacterSearchParams& params = {});

private:
    std::shared_ptr<HttpClient> http_;
    std::shared_ptr<RateLimiter> limiter_;
    
    json fetchJson(const std::string& endpoint, const QueryParams& params = {});
};

} // namespace jikan

#endif // JIKAN_ENDPOINTS_CHARACTERS_ENDPOINT_HPP
