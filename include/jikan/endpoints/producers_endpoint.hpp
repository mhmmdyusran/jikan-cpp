#ifndef JIKAN_ENDPOINTS_PRODUCERS_ENDPOINT_HPP
#define JIKAN_ENDPOINTS_PRODUCERS_ENDPOINT_HPP

#include "../http_client.hpp"
#include "../rate_limiter.hpp"
#include "../types/producer.hpp"
#include "../types/common.hpp"
#include <memory>
#include <string>
#include <vector>

namespace jikan {

/**
 * @brief Producer search parameters
 */
struct ProducerSearchParams {
    std::optional<int> page;
    std::optional<int> limit;
    std::optional<std::string> q;
    std::optional<std::string> order_by;   // mal_id, count, favorites, established
    std::optional<std::string> sort;       // asc, desc
    std::optional<std::string> letter;
    
    QueryParams toQueryParams() const {
        QueryParams params;
        if (page) params["page"] = std::to_string(*page);
        if (limit) params["limit"] = std::to_string(*limit);
        if (q) params["q"] = *q;
        if (order_by) params["order_by"] = *order_by;
        if (sort) params["sort"] = *sort;
        if (letter) params["letter"] = *letter;
        return params;
    }
};

/**
 * @brief Producers API endpoints
 */
class ProducersEndpoint {
public:
    ProducersEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter);
    
    Producer getById(int id);
    Producer getFullById(int id);
    std::vector<ExternalLink> getExternal(int id);
    ApiResponse<std::vector<Producer>> search(const ProducerSearchParams& params = {});

private:
    std::shared_ptr<HttpClient> http_;
    std::shared_ptr<RateLimiter> limiter_;
    
    json fetchJson(const std::string& endpoint, const QueryParams& params = {});
};

} // namespace jikan

#endif // JIKAN_ENDPOINTS_PRODUCERS_ENDPOINT_HPP
