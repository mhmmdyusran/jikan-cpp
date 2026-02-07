#include "jikan/endpoints/characters_endpoint.hpp"
#include "jikan/exceptions.hpp"

namespace jikan {

CharactersEndpoint::CharactersEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter)
    : http_(std::move(http)), limiter_(std::move(limiter)) {}

json CharactersEndpoint::fetchJson(const std::string& endpoint, const QueryParams& params) {
    limiter_->acquire();
    
    auto response = http_->get(endpoint, params);
    
    if (response.isNotFound()) {
        throw NotFoundException("Character not found");
    }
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

Character CharactersEndpoint::getById(int id) {
    auto j = fetchJson("/characters/" + std::to_string(id));
    return j["data"].get<Character>();
}

Character CharactersEndpoint::getFullById(int id) {
    auto j = fetchJson("/characters/" + std::to_string(id) + "/full");
    return j["data"].get<Character>();
}

std::vector<CharacterAnimeAppearance> CharactersEndpoint::getAnime(int id) {
    auto j = fetchJson("/characters/" + std::to_string(id) + "/anime");
    return j["data"].get<std::vector<CharacterAnimeAppearance>>();
}

std::vector<CharacterMangaAppearance> CharactersEndpoint::getManga(int id) {
    auto j = fetchJson("/characters/" + std::to_string(id) + "/manga");
    return j["data"].get<std::vector<CharacterMangaAppearance>>();
}

std::vector<CharacterVoice> CharactersEndpoint::getVoices(int id) {
    auto j = fetchJson("/characters/" + std::to_string(id) + "/voices");
    return j["data"].get<std::vector<CharacterVoice>>();
}

std::vector<CharacterPicture> CharactersEndpoint::getPictures(int id) {
    auto j = fetchJson("/characters/" + std::to_string(id) + "/pictures");
    return j["data"].get<std::vector<CharacterPicture>>();
}

ApiResponse<std::vector<Character>> CharactersEndpoint::search(const CharacterSearchParams& params) {
    auto j = fetchJson("/characters", params.toQueryParams());
    return j.get<ApiResponse<std::vector<Character>>>();
}

} // namespace jikan
