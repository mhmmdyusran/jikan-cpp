#ifndef JIKAN_ENDPOINTS_MANGA_ENDPOINT_HPP
#define JIKAN_ENDPOINTS_MANGA_ENDPOINT_HPP

#include "../http_client.hpp"
#include "../rate_limiter.hpp"
#include "../types/manga.hpp"
#include "../types/anime.hpp"  // For ForumTopic, Picture, MoreInfo
#include "../types/common.hpp"
#include <memory>
#include <string>
#include <vector>

namespace jikan {

/**
 * @brief Search parameters for manga
 */
struct MangaSearchParams {
    std::optional<std::string> q;
    std::optional<int> page;
    std::optional<int> limit;
    std::optional<std::string> type;           // manga, novel, lightnovel, oneshot, doujin, manhwa, manhua
    std::optional<double> score;
    std::optional<double> min_score;
    std::optional<double> max_score;
    std::optional<std::string> status;         // publishing, complete, hiatus, discontinued, upcoming
    std::optional<bool> sfw;
    std::optional<std::string> genres;
    std::optional<std::string> genres_exclude;
    std::optional<std::string> order_by;
    std::optional<std::string> sort;
    std::optional<std::string> letter;
    std::optional<std::string> magazines;
    std::optional<std::string> start_date;
    std::optional<std::string> end_date;
    
    QueryParams toQueryParams() const {
        QueryParams params;
        if (q) params["q"] = *q;
        if (page) params["page"] = std::to_string(*page);
        if (limit) params["limit"] = std::to_string(*limit);
        if (type) params["type"] = *type;
        if (score) params["score"] = std::to_string(*score);
        if (min_score) params["min_score"] = std::to_string(*min_score);
        if (max_score) params["max_score"] = std::to_string(*max_score);
        if (status) params["status"] = *status;
        if (sfw) params["sfw"] = *sfw ? "true" : "false";
        if (genres) params["genres"] = *genres;
        if (genres_exclude) params["genres_exclude"] = *genres_exclude;
        if (order_by) params["order_by"] = *order_by;
        if (sort) params["sort"] = *sort;
        if (letter) params["letter"] = *letter;
        if (magazines) params["magazines"] = *magazines;
        if (start_date) params["start_date"] = *start_date;
        if (end_date) params["end_date"] = *end_date;
        return params;
    }
};

/**
 * @brief Manga API endpoints
 */
class MangaEndpoint {
public:
    MangaEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter);
    
    // Main endpoints
    Manga getById(int id);
    Manga getFullById(int id);
    
    // Sub-endpoints
    std::vector<MangaCharacter> getCharacters(int id);
    ApiResponse<std::vector<MangaNews>> getNews(int id, int page = 1);
    std::vector<ForumTopic> getForum(int id, const std::string& filter = "");
    std::vector<Picture> getPictures(int id);
    MangaStatistics getStatistics(int id);
    MoreInfo getMoreInfo(int id);
    std::vector<MangaRecommendation> getRecommendations(int id);
    ApiResponse<std::vector<MangaUserUpdate>> getUserUpdates(int id, int page = 1);
    ApiResponse<std::vector<MangaReview>> getReviews(int id, int page = 1);
    std::vector<Relation> getRelations(int id);
    std::vector<ExternalLink> getExternal(int id);
    
    // Search
    ApiResponse<std::vector<Manga>> search(const MangaSearchParams& params = {});

private:
    std::shared_ptr<HttpClient> http_;
    std::shared_ptr<RateLimiter> limiter_;
    
    json fetchJson(const std::string& endpoint, const QueryParams& params = {});
};

} // namespace jikan

#endif // JIKAN_ENDPOINTS_MANGA_ENDPOINT_HPP
