#ifndef JIKAN_ENDPOINTS_USERS_ENDPOINT_HPP
#define JIKAN_ENDPOINTS_USERS_ENDPOINT_HPP

#include "../http_client.hpp"
#include "../rate_limiter.hpp"
#include "../types/user.hpp"
#include "../types/anime.hpp"   // For AnimeReview, AnimeRecommendation
#include "../types/common.hpp"
#include <memory>
#include <string>
#include <vector>

namespace jikan {

/**
 * @brief Search parameters for users
 */
struct UserSearchParams {
    std::optional<std::string> q;
    std::optional<int> page;
    std::optional<int> limit;
    std::optional<std::string> gender;     // male, female, nonbinary
    std::optional<std::string> location;
    std::optional<int> min_age;
    std::optional<int> max_age;
    
    QueryParams toQueryParams() const {
        QueryParams params;
        if (q) params["q"] = *q;
        if (page) params["page"] = std::to_string(*page);
        if (limit) params["limit"] = std::to_string(*limit);
        if (gender) params["gender"] = *gender;
        if (location) params["location"] = *location;
        if (min_age) params["min_age"] = std::to_string(*min_age);
        if (max_age) params["max_age"] = std::to_string(*max_age);
        return params;
    }
};

/**
 * @brief User anime/manga list parameters
 */
struct UserListParams {
    std::optional<std::string> status;     // watching, completed, onhold, dropped, plantowatch (or reading equivalents)
    
    QueryParams toQueryParams() const {
        QueryParams params;
        if (status) params["status"] = *status;
        return params;
    }
};

/**
 * @brief Users API endpoints
 */
class UsersEndpoint {
public:
    UsersEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter);
    
    // Main endpoints
    User getByUsername(const std::string& username);
    User getFullByUsername(const std::string& username);
    User getById(int id);
    
    // Sub-endpoints
    UserStatistics getStatistics(const std::string& username);
    UserFavorites getFavorites(const std::string& username);
    std::vector<UserUpdate> getUserUpdates(const std::string& username);
    UserAbout getAbout(const std::string& username);
    std::vector<UserHistoryEntry> getHistory(const std::string& username, const std::string& type = "");
    ApiResponse<std::vector<UserFriend>> getFriends(const std::string& username, int page = 1);
    ApiResponse<std::vector<UserAnimeListEntry>> getAnimeList(const std::string& username, const UserListParams& params = {});
    ApiResponse<std::vector<UserMangaListEntry>> getMangaList(const std::string& username, const UserListParams& params = {});
    ApiResponse<std::vector<AnimeReview>> getReviews(const std::string& username, int page = 1);
    ApiResponse<std::vector<AnimeRecommendation>> getRecommendations(const std::string& username, int page = 1);
    ApiResponse<std::vector<UserClub>> getClubs(const std::string& username, int page = 1);
    std::vector<ExternalLink> getExternal(const std::string& username);
    
    // Search
    ApiResponse<std::vector<User>> search(const UserSearchParams& params = {});

private:
    std::shared_ptr<HttpClient> http_;
    std::shared_ptr<RateLimiter> limiter_;
    
    json fetchJson(const std::string& endpoint, const QueryParams& params = {});
};

} // namespace jikan

#endif // JIKAN_ENDPOINTS_USERS_ENDPOINT_HPP
