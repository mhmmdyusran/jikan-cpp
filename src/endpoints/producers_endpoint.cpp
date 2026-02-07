#include "jikan/endpoints/producers_endpoint.hpp"
#include "jikan/exceptions.hpp"

namespace jikan {

ProducersEndpoint::ProducersEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter)
    : http_(std::move(http)), limiter_(std::move(limiter)) {}

json ProducersEndpoint::fetchJson(const std::string& endpoint, const QueryParams& params) {
    limiter_->acquire();
    
    auto response = http_->get(endpoint, params);
    
    if (response.isNotFound()) {
        throw NotFoundException("Producer not found");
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

Producer ProducersEndpoint::getById(int id) {
    auto j = fetchJson("/producers/" + std::to_string(id));
    return j["data"].get<Producer>();
}

Producer ProducersEndpoint::getFullById(int id) {
    auto j = fetchJson("/producers/" + std::to_string(id) + "/full");
    return j["data"].get<Producer>();
}

std::vector<ExternalLink> ProducersEndpoint::getExternal(int id) {
    auto j = fetchJson("/producers/" + std::to_string(id) + "/external");
    return j["data"].get<std::vector<ExternalLink>>();
}

ApiResponse<std::vector<Producer>> ProducersEndpoint::search(const ProducerSearchParams& params) {
    auto j = fetchJson("/producers", params.toQueryParams());
    return j.get<ApiResponse<std::vector<Producer>>>();
}

} // namespace jikan
