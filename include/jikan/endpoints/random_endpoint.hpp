#ifndef JIKAN_ENDPOINTS_RANDOM_ENDPOINT_HPP
#define JIKAN_ENDPOINTS_RANDOM_ENDPOINT_HPP

#include "../http_client.hpp"
#include "../rate_limiter.hpp"
#include "../types/anime.hpp"
#include "../types/manga.hpp"
#include "../types/character.hpp"
#include "../types/person.hpp"
#include "../types/user.hpp"
#include <memory>

namespace jikan {

/**
 * @brief Random API endpoints
 */
class RandomEndpoint {
public:
    RandomEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter);
    
    Anime getAnime();
    Manga getManga();
    Character getCharacter();
    Person getPerson();
    User getUser();

private:
    std::shared_ptr<HttpClient> http_;
    std::shared_ptr<RateLimiter> limiter_;
    
    json fetchJson(const std::string& endpoint);
};

} // namespace jikan

#endif // JIKAN_ENDPOINTS_RANDOM_ENDPOINT_HPP
