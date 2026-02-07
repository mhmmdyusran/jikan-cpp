#include "jikan/endpoints/clubs_endpoint.hpp"
#include "jikan/exceptions.hpp"

namespace jikan {

ClubsEndpoint::ClubsEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter)
    : http_(std::move(http)), limiter_(std::move(limiter)) {}

json ClubsEndpoint::fetchJson(const std::string& endpoint, const QueryParams& params) {
    limiter_->acquire();
    
    auto response = http_->get(endpoint, params);
    
    if (response.isNotFound()) {
        throw NotFoundException("Club not found");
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

Club ClubsEndpoint::getById(int id) {
    auto j = fetchJson("/clubs/" + std::to_string(id));
    return j["data"].get<Club>();
}

ApiResponse<std::vector<ClubMember>> ClubsEndpoint::getMembers(int id, int page) {
    QueryParams params;
    params["page"] = std::to_string(page);
    auto j = fetchJson("/clubs/" + std::to_string(id) + "/members", params);
    return j.get<ApiResponse<std::vector<ClubMember>>>();
}

std::vector<ClubStaff> ClubsEndpoint::getStaff(int id) {
    auto j = fetchJson("/clubs/" + std::to_string(id) + "/staff");
    return j["data"].get<std::vector<ClubStaff>>();
}

std::vector<ClubRelation> ClubsEndpoint::getRelations(int id) {
    auto j = fetchJson("/clubs/" + std::to_string(id) + "/relations");
    return j["data"].get<std::vector<ClubRelation>>();
}

ApiResponse<std::vector<Club>> ClubsEndpoint::search(const ClubSearchParams& params) {
    auto j = fetchJson("/clubs", params.toQueryParams());
    return j.get<ApiResponse<std::vector<Club>>>();
}

} // namespace jikan
