#include "jikan/endpoints/random_endpoint.hpp"
#include "jikan/exceptions.hpp"

namespace jikan {

RandomEndpoint::RandomEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter)
    : http_(std::move(http)), limiter_(std::move(limiter)) {}

json RandomEndpoint::fetchJson(const std::string& endpoint) {
    limiter_->acquire();
    
    auto response = http_->get(endpoint);
    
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

Anime RandomEndpoint::getAnime() {
    auto j = fetchJson("/random/anime");
    return j["data"].get<Anime>();
}

Manga RandomEndpoint::getManga() {
    auto j = fetchJson("/random/manga");
    return j["data"].get<Manga>();
}

Character RandomEndpoint::getCharacter() {
    auto j = fetchJson("/random/characters");
    return j["data"].get<Character>();
}

Person RandomEndpoint::getPerson() {
    auto j = fetchJson("/random/people");
    return j["data"].get<Person>();
}

User RandomEndpoint::getUser() {
    auto j = fetchJson("/random/users");
    return j["data"].get<User>();
}

} // namespace jikan
