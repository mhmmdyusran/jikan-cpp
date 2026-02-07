#include "jikan/endpoints/magazines_endpoint.hpp"
#include "jikan/exceptions.hpp"

namespace jikan {

MagazinesEndpoint::MagazinesEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter)
    : http_(std::move(http)), limiter_(std::move(limiter)) {}

json MagazinesEndpoint::fetchJson(const std::string& endpoint, const QueryParams& params) {
    limiter_->acquire();
    
    auto response = http_->get(endpoint, params);
    
    if (response.isNotFound()) {
        throw NotFoundException("Magazine not found");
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

Magazine MagazinesEndpoint::getById(int id) {
    auto j = fetchJson("/magazines/" + std::to_string(id));
    return j["data"].get<Magazine>();
}

ApiResponse<std::vector<Magazine>> MagazinesEndpoint::search(const MagazineSearchParams& params) {
    auto j = fetchJson("/magazines", params.toQueryParams());
    return j.get<ApiResponse<std::vector<Magazine>>>();
}

} // namespace jikan
