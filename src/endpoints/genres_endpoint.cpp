#include "jikan/endpoints/genres_endpoint.hpp"
#include "jikan/exceptions.hpp"

namespace jikan {

GenresEndpoint::GenresEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter)
    : http_(std::move(http)), limiter_(std::move(limiter)) {}

json GenresEndpoint::fetchJson(const std::string& endpoint, const QueryParams& params) {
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

std::vector<Genre> GenresEndpoint::getAnimeGenres(const GenreParams& params) {
    auto j = fetchJson("/genres/anime", params.toQueryParams());
    return j["data"].get<std::vector<Genre>>();
}

std::vector<Genre> GenresEndpoint::getMangaGenres(const GenreParams& params) {
    auto j = fetchJson("/genres/manga", params.toQueryParams());
    return j["data"].get<std::vector<Genre>>();
}

} // namespace jikan
