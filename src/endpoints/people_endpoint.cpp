#include "jikan/endpoints/people_endpoint.hpp"
#include "jikan/exceptions.hpp"

namespace jikan {

PeopleEndpoint::PeopleEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter)
    : http_(std::move(http)), limiter_(std::move(limiter)) {}

json PeopleEndpoint::fetchJson(const std::string& endpoint, const QueryParams& params) {
    limiter_->acquire();
    
    auto response = http_->get(endpoint, params);
    
    if (response.isNotFound()) {
        throw NotFoundException("Person not found");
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

Person PeopleEndpoint::getById(int id) {
    auto j = fetchJson("/people/" + std::to_string(id));
    return j["data"].get<Person>();
}

Person PeopleEndpoint::getFullById(int id) {
    auto j = fetchJson("/people/" + std::to_string(id) + "/full");
    return j["data"].get<Person>();
}

std::vector<PersonAnimeRole> PeopleEndpoint::getAnime(int id) {
    auto j = fetchJson("/people/" + std::to_string(id) + "/anime");
    return j["data"].get<std::vector<PersonAnimeRole>>();
}

std::vector<PersonVoiceRole> PeopleEndpoint::getVoices(int id) {
    auto j = fetchJson("/people/" + std::to_string(id) + "/voices");
    return j["data"].get<std::vector<PersonVoiceRole>>();
}

std::vector<PersonMangaRole> PeopleEndpoint::getManga(int id) {
    auto j = fetchJson("/people/" + std::to_string(id) + "/manga");
    return j["data"].get<std::vector<PersonMangaRole>>();
}

std::vector<PersonPicture> PeopleEndpoint::getPictures(int id) {
    auto j = fetchJson("/people/" + std::to_string(id) + "/pictures");
    return j["data"].get<std::vector<PersonPicture>>();
}

ApiResponse<std::vector<Person>> PeopleEndpoint::search(const PeopleSearchParams& params) {
    auto j = fetchJson("/people", params.toQueryParams());
    return j.get<ApiResponse<std::vector<Person>>>();
}

} // namespace jikan
