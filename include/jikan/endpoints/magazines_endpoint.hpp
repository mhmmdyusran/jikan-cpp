#ifndef JIKAN_ENDPOINTS_MAGAZINES_ENDPOINT_HPP
#define JIKAN_ENDPOINTS_MAGAZINES_ENDPOINT_HPP

#include "../http_client.hpp"
#include "../rate_limiter.hpp"
#include "../types/magazine.hpp"
#include "../types/common.hpp"
#include <memory>
#include <string>
#include <vector>

namespace jikan {

/**
 * @brief Magazine search parameters
 */
struct MagazineSearchParams {
    std::optional<int> page;
    std::optional<int> limit;
    std::optional<std::string> q;
    std::optional<std::string> order_by;   // mal_id, name, count
    std::optional<std::string> sort;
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
 * @brief Magazines API endpoints
 */
class MagazinesEndpoint {
public:
    MagazinesEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter);
    
    Magazine getById(int id);
    ApiResponse<std::vector<Magazine>> search(const MagazineSearchParams& params = {});

private:
    std::shared_ptr<HttpClient> http_;
    std::shared_ptr<RateLimiter> limiter_;
    
    json fetchJson(const std::string& endpoint, const QueryParams& params = {});
};

} // namespace jikan

#endif // JIKAN_ENDPOINTS_MAGAZINES_ENDPOINT_HPP
