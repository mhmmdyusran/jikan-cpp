#include "jikan/endpoints/users_endpoint.hpp"
#include "jikan/endpoints/anime_endpoint.hpp"  // For AnimeReview, AnimeRecommendation
#include "jikan/exceptions.hpp"

namespace jikan {

UsersEndpoint::UsersEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter)
    : http_(std::move(http)), limiter_(std::move(limiter)) {}

json UsersEndpoint::fetchJson(const std::string& endpoint, const QueryParams& params) {
    limiter_->acquire();
    
    auto response = http_->get(endpoint, params);
    
    if (response.isNotFound()) {
        throw NotFoundException("User not found");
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

User UsersEndpoint::getByUsername(const std::string& username) {
    auto j = fetchJson("/users/" + username);
    return j["data"].get<User>();
}

User UsersEndpoint::getFullByUsername(const std::string& username) {
    auto j = fetchJson("/users/" + username + "/full");
    return j["data"].get<User>();
}

User UsersEndpoint::getById(int id) {
    auto j = fetchJson("/users/userbyid/" + std::to_string(id));
    return j["data"].get<User>();
}

UserStatistics UsersEndpoint::getStatistics(const std::string& username) {
    auto j = fetchJson("/users/" + username + "/statistics");
    return j["data"].get<UserStatistics>();
}

UserFavorites UsersEndpoint::getFavorites(const std::string& username) {
    auto j = fetchJson("/users/" + username + "/favorites");
    return j["data"].get<UserFavorites>();
}

std::vector<UserUpdate> UsersEndpoint::getUserUpdates(const std::string& username) {
    auto j = fetchJson("/users/" + username + "/userupdates");
    return j["data"].get<std::vector<UserUpdate>>();
}

UserAbout UsersEndpoint::getAbout(const std::string& username) {
    auto j = fetchJson("/users/" + username + "/about");
    return j["data"].get<UserAbout>();
}

std::vector<UserHistoryEntry> UsersEndpoint::getHistory(const std::string& username, const std::string& type) {
    QueryParams params;
    if (!type.empty()) params["type"] = type;
    auto j = fetchJson("/users/" + username + "/history", params);
    return j["data"].get<std::vector<UserHistoryEntry>>();
}

ApiResponse<std::vector<UserFriend>> UsersEndpoint::getFriends(const std::string& username, int page) {
    QueryParams params;
    params["page"] = std::to_string(page);
    auto j = fetchJson("/users/" + username + "/friends", params);
    return j.get<ApiResponse<std::vector<UserFriend>>>();
}

ApiResponse<std::vector<UserAnimeListEntry>> UsersEndpoint::getAnimeList(const std::string& username, const UserListParams& params) {
    auto j = fetchJson("/users/" + username + "/animelist", params.toQueryParams());
    return j.get<ApiResponse<std::vector<UserAnimeListEntry>>>();
}

ApiResponse<std::vector<UserMangaListEntry>> UsersEndpoint::getMangaList(const std::string& username, const UserListParams& params) {
    auto j = fetchJson("/users/" + username + "/mangalist", params.toQueryParams());
    return j.get<ApiResponse<std::vector<UserMangaListEntry>>>();
}

ApiResponse<std::vector<AnimeReview>> UsersEndpoint::getReviews(const std::string& username, int page) {
    QueryParams params;
    params["page"] = std::to_string(page);
    auto j = fetchJson("/users/" + username + "/reviews", params);
    return j.get<ApiResponse<std::vector<AnimeReview>>>();
}

ApiResponse<std::vector<AnimeRecommendation>> UsersEndpoint::getRecommendations(const std::string& username, int page) {
    QueryParams params;
    params["page"] = std::to_string(page);
    auto j = fetchJson("/users/" + username + "/recommendations", params);
    return j.get<ApiResponse<std::vector<AnimeRecommendation>>>();
}

ApiResponse<std::vector<UserClub>> UsersEndpoint::getClubs(const std::string& username, int page) {
    QueryParams params;
    params["page"] = std::to_string(page);
    auto j = fetchJson("/users/" + username + "/clubs", params);
    return j.get<ApiResponse<std::vector<UserClub>>>();
}

std::vector<ExternalLink> UsersEndpoint::getExternal(const std::string& username) {
    auto j = fetchJson("/users/" + username + "/external");
    return j["data"].get<std::vector<ExternalLink>>();
}

ApiResponse<std::vector<User>> UsersEndpoint::search(const UserSearchParams& params) {
    auto j = fetchJson("/users", params.toQueryParams());
    return j.get<ApiResponse<std::vector<User>>>();
}

} // namespace jikan
