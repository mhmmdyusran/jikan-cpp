#ifndef JIKAN_ENDPOINTS_ANIME_ENDPOINT_HPP
#define JIKAN_ENDPOINTS_ANIME_ENDPOINT_HPP

#include "../http_client.hpp"
#include "../rate_limiter.hpp"
#include "../types/anime.hpp"
#include "../types/common.hpp"
#include <memory>
#include <string>
#include <vector>

namespace jikan {

/**
 * @brief Search parameters for anime
 */
struct AnimeSearchParams {
    std::optional<std::string> q;              // Search query
    std::optional<int> page;
    std::optional<int> limit;                  // Max 25
    std::optional<std::string> type;           // tv, movie, ova, special, ona, music
    std::optional<double> score;
    std::optional<double> min_score;
    std::optional<double> max_score;
    std::optional<std::string> status;         // airing, complete, upcoming
    std::optional<std::string> rating;         // g, pg, pg13, r17, r, rx
    std::optional<bool> sfw;
    std::optional<std::string> genres;         // Comma separated genre IDs
    std::optional<std::string> genres_exclude;
    std::optional<std::string> order_by;       // mal_id, title, start_date, end_date, episodes, score, etc.
    std::optional<std::string> sort;           // asc, desc
    std::optional<std::string> letter;         // First letter filter
    std::optional<std::string> producers;      // Comma separated producer IDs
    std::optional<std::string> start_date;     // Format: YYYY-MM-DD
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
        if (rating) params["rating"] = *rating;
        if (sfw) params["sfw"] = *sfw ? "true" : "false";
        if (genres) params["genres"] = *genres;
        if (genres_exclude) params["genres_exclude"] = *genres_exclude;
        if (order_by) params["order_by"] = *order_by;
        if (sort) params["sort"] = *sort;
        if (letter) params["letter"] = *letter;
        if (producers) params["producers"] = *producers;
        if (start_date) params["start_date"] = *start_date;
        if (end_date) params["end_date"] = *end_date;
        return params;
    }
};

/**
 * @brief Anime API endpoints
 */
class AnimeEndpoint {
public:
    AnimeEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter);
    
    // Main endpoints
    Anime getById(int id);
    Anime getFullById(int id);
    
    // Sub-endpoints
    std::vector<AnimeCharacter> getCharacters(int id);
    std::vector<AnimeStaff> getStaff(int id);
    ApiResponse<std::vector<AnimeEpisode>> getEpisodes(int id, int page = 1);
    AnimeEpisode getEpisode(int id, int episode);
    ApiResponse<std::vector<AnimeNews>> getNews(int id, int page = 1);
    std::vector<ForumTopic> getForum(int id, const std::string& filter = "");
    AnimeVideos getVideos(int id);
    ApiResponse<std::vector<VideoEpisode>> getVideosEpisodes(int id, int page = 1);
    std::vector<Picture> getPictures(int id);
    AnimeStatistics getStatistics(int id);
    MoreInfo getMoreInfo(int id);
    std::vector<AnimeRecommendation> getRecommendations(int id);
    ApiResponse<std::vector<AnimeUserUpdate>> getUserUpdates(int id, int page = 1);
    ApiResponse<std::vector<AnimeReview>> getReviews(int id, int page = 1);
    std::vector<Relation> getRelations(int id);
    ThemeSongs getThemes(int id);
    std::vector<ExternalLink> getExternal(int id);
    std::vector<StreamingLink> getStreaming(int id);
    
    // Search
    ApiResponse<std::vector<Anime>> search(const AnimeSearchParams& params = {});

private:
    std::shared_ptr<HttpClient> http_;
    std::shared_ptr<RateLimiter> limiter_;
    
    json fetchJson(const std::string& endpoint, const QueryParams& params = {});
};

} // namespace jikan

#endif // JIKAN_ENDPOINTS_ANIME_ENDPOINT_HPP
