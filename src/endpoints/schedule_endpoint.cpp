#include "jikan/endpoints/schedule_endpoint.hpp"
#include "jikan/exceptions.hpp"

namespace jikan {

ScheduleEndpoint::ScheduleEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter)
    : http_(std::move(http)), limiter_(std::move(limiter)) {}

json ScheduleEndpoint::fetchJson(const std::string& endpoint, const QueryParams& params) {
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

ApiResponse<std::vector<Anime>> ScheduleEndpoint::getSchedule(const ScheduleParams& params) {
    auto j = fetchJson("/schedules", params.toQueryParams());
    return j.get<ApiResponse<std::vector<Anime>>>();
}

} // namespace jikan
