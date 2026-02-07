#include "jikan/endpoints/seasons_endpoint.hpp"
#include "jikan/exceptions.hpp"

namespace jikan {

SeasonsEndpoint::SeasonsEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter)
    : http_(std::move(http)), limiter_(std::move(limiter)) {}

json SeasonsEndpoint::fetchJson(const std::string& endpoint, const QueryParams& params) {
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

ApiResponse<std::vector<Anime>> SeasonsEndpoint::getNow(const SeasonParams& params) {
    auto j = fetchJson("/seasons/now", params.toQueryParams());
    return j.get<ApiResponse<std::vector<Anime>>>();
}

ApiResponse<std::vector<Anime>> SeasonsEndpoint::getSeason(int year, const std::string& season, const SeasonParams& params) {
    auto j = fetchJson("/seasons/" + std::to_string(year) + "/" + season, params.toQueryParams());
    return j.get<ApiResponse<std::vector<Anime>>>();
}

ApiResponse<std::vector<Anime>> SeasonsEndpoint::getUpcoming(const SeasonParams& params) {
    auto j = fetchJson("/seasons/upcoming", params.toQueryParams());
    return j.get<ApiResponse<std::vector<Anime>>>();
}

std::vector<Season> SeasonsEndpoint::getArchive() {
    auto j = fetchJson("/seasons");
    return j["data"].get<std::vector<Season>>();
}

} // namespace jikan
