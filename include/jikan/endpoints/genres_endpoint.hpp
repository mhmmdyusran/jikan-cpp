#ifndef JIKAN_ENDPOINTS_GENRES_ENDPOINT_HPP
#define JIKAN_ENDPOINTS_GENRES_ENDPOINT_HPP

#include "../http_client.hpp"
#include "../rate_limiter.hpp"
#include "../types/genre.hpp"
#include "../types/common.hpp"
#include <memory>
#include <string>
#include <vector>

namespace jikan {

/**
 * @brief Genre filter parameters
 */
struct GenreParams {
    std::optional<std::string> filter;     // genres, explicit_genres, themes, demographics
    
    QueryParams toQueryParams() const {
        QueryParams params;
        if (filter) params["filter"] = *filter;
        return params;
    }
};

/**
 * @brief Genres API endpoints
 */
class GenresEndpoint {
public:
    GenresEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter);
    
    std::vector<Genre> getAnimeGenres(const GenreParams& params = {});
    std::vector<Genre> getMangaGenres(const GenreParams& params = {});

private:
    std::shared_ptr<HttpClient> http_;
    std::shared_ptr<RateLimiter> limiter_;
    
    json fetchJson(const std::string& endpoint, const QueryParams& params = {});
};

} // namespace jikan

#endif // JIKAN_ENDPOINTS_GENRES_ENDPOINT_HPP
