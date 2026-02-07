#ifndef JIKAN_ENDPOINTS_SCHEDULE_ENDPOINT_HPP
#define JIKAN_ENDPOINTS_SCHEDULE_ENDPOINT_HPP

#include "../http_client.hpp"
#include "../rate_limiter.hpp"
#include "../types/anime.hpp"
#include "../types/common.hpp"
#include <memory>
#include <string>
#include <vector>

namespace jikan {

/**
 * @brief Schedule filter parameters
 */
struct ScheduleParams {
    std::optional<std::string> filter;     // monday, tuesday, wednesday, thursday, friday, saturday, sunday, unknown, other
    std::optional<bool> sfw;
    std::optional<bool> unapproved;
    std::optional<int> page;
    std::optional<int> limit;
    std::optional<bool> kids;              // Filter for kids anime
    
    QueryParams toQueryParams() const {
        QueryParams params;
        if (filter) params["filter"] = *filter;
        if (sfw) params["sfw"] = *sfw ? "true" : "false";
        if (unapproved) params["unapproved"] = *unapproved ? "true" : "false";
        if (page) params["page"] = std::to_string(*page);
        if (limit) params["limit"] = std::to_string(*limit);
        if (kids) params["kids"] = *kids ? "true" : "false";
        return params;
    }
};

/**
 * @brief Schedule API endpoints
 */
class ScheduleEndpoint {
public:
    ScheduleEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter);
    
    // Get full schedule or by day
    ApiResponse<std::vector<Anime>> getSchedule(const ScheduleParams& params = {});

private:
    std::shared_ptr<HttpClient> http_;
    std::shared_ptr<RateLimiter> limiter_;
    
    json fetchJson(const std::string& endpoint, const QueryParams& params = {});
};

} // namespace jikan

#endif // JIKAN_ENDPOINTS_SCHEDULE_ENDPOINT_HPP
