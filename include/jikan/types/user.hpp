#ifndef JIKAN_TYPES_USER_HPP
#define JIKAN_TYPES_USER_HPP

#include "common.hpp"
#include <string>
#include <vector>
#include <optional>

namespace jikan {

/**
 * @brief User anime statistics
 */
struct UserAnimeStatistics {
    double days_watched = 0.0;
    double mean_score = 0.0;
    int watching = 0;
    int completed = 0;
    int on_hold = 0;
    int dropped = 0;
    int plan_to_watch = 0;
    int total_entries = 0;
    int rewatched = 0;
    int episodes_watched = 0;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(UserAnimeStatistics, days_watched, mean_score, watching, completed, on_hold, dropped, plan_to_watch, total_entries, rewatched, episodes_watched)
};

/**
 * @brief User manga statistics
 */
struct UserMangaStatistics {
    double days_read = 0.0;
    double mean_score = 0.0;
    int reading = 0;
    int completed = 0;
    int on_hold = 0;
    int dropped = 0;
    int plan_to_read = 0;
    int total_entries = 0;
    int reread = 0;
    int chapters_read = 0;
    int volumes_read = 0;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(UserMangaStatistics, days_read, mean_score, reading, completed, on_hold, dropped, plan_to_read, total_entries, reread, chapters_read, volumes_read)
};

/**
 * @brief User statistics combined
 */
struct UserStatistics {
    UserAnimeStatistics anime;
    UserMangaStatistics manga;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(UserStatistics, anime, manga)
};

/**
 * @brief Favorite anime/manga/character/person entry
 */
struct FavoriteEntry {
    int mal_id = 0;
    std::string url;
    Images images;
    std::string title;  // or name for characters/people
    std::optional<std::string> type;
    std::optional<int> start_year;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(FavoriteEntry, mal_id, url, images, title, type, start_year)
};

/**
 * @brief User favorites
 */
struct UserFavorites {
    std::vector<FavoriteEntry> anime;
    std::vector<FavoriteEntry> manga;
    std::vector<FavoriteEntry> characters;
    std::vector<FavoriteEntry> people;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(UserFavorites, anime, manga, characters, people)
};

/**
 * @brief User about text
 */
struct UserAbout {
    std::optional<std::string> about;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(UserAbout, about)
};

/**
 * @brief Complete User model with all fields from Jikan API
 */
struct User {
    int mal_id = 0;
    std::string username;
    std::string url;
    Images images;
    std::optional<std::string> last_online;
    std::optional<std::string> gender;
    std::optional<std::string> birthday;
    std::optional<std::string> location;
    std::optional<std::string> joined;
    
    // Full response additional fields (now using complete types)
    std::optional<UserStatistics> statistics;
    std::optional<UserFavorites> favorites;
    std::optional<UserAbout> about;
    std::vector<ExternalLink> external;
};

// JSON parsing for User
inline void from_json(const json& j, User& u) {
    if (j.contains("mal_id")) u.mal_id = j["mal_id"].get<int>();
    if (j.contains("username")) u.username = j["username"].get<std::string>();
    if (j.contains("url")) u.url = j["url"].get<std::string>();
    if (j.contains("images")) u.images = j["images"].get<Images>();
    if (j.contains("last_online") && !j["last_online"].is_null()) 
        u.last_online = j["last_online"].get<std::string>();
    if (j.contains("gender") && !j["gender"].is_null()) 
        u.gender = j["gender"].get<std::string>();
    if (j.contains("birthday") && !j["birthday"].is_null()) 
        u.birthday = j["birthday"].get<std::string>();
    if (j.contains("location") && !j["location"].is_null()) 
        u.location = j["location"].get<std::string>();
    if (j.contains("joined") && !j["joined"].is_null()) 
        u.joined = j["joined"].get<std::string>();
    if (j.contains("statistics") && !j["statistics"].is_null()) 
        u.statistics = j["statistics"].get<UserStatistics>();
    if (j.contains("favorites") && !j["favorites"].is_null()) 
        u.favorites = j["favorites"].get<UserFavorites>();
    if (j.contains("about") && !j["about"].is_null()) {
        if (j["about"].is_string()) {
            UserAbout about;
            about.about = j["about"].get<std::string>();
            u.about = about;
        }
    }
    if (j.contains("external")) 
        u.external = j["external"].get<std::vector<ExternalLink>>();
}

/**
 * @brief User update entry
 */
struct UserUpdate {
    struct EntryInfo {
        int mal_id = 0;
        std::string url;
        Images images;
        std::string title;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(EntryInfo, mal_id, url, images, title)
    } entry;
    
    std::optional<int> score;
    std::string status;
    std::optional<int> episodes_seen;
    std::optional<int> episodes_total;
    std::optional<int> chapters_read;
    std::optional<int> chapters_total;
    std::string date;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(UserUpdate, entry, score, status, date)
};

/**
 * @brief User history entry
 */
struct UserHistoryEntry {
    struct EntryInfo {
        int mal_id = 0;
        std::string type;
        std::string name;
        std::string url;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(EntryInfo, mal_id, type, name, url)
    } entry;
    
    int increment = 0;
    std::string date;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(UserHistoryEntry, entry, increment, date)
};

/**
 * @brief User friend
 */
struct UserFriend {
    struct UserInfo {
        std::string username;
        std::string url;
        Images images;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(UserInfo, username, url, images)
    } user;
    
    std::optional<std::string> last_online;
    std::string friends_since;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(UserFriend, user, last_online, friends_since)
};

/**
 * @brief User anime list entry
 */
struct UserAnimeListEntry {
    int mal_id = 0;
    std::string title;
    std::string url;
    Images images;
    std::optional<std::string> type;
    std::optional<int> episodes;
    std::string status;
    int watching_status = 0;
    int score = 0;
    int episodes_watched = 0;
    bool is_rewatching = false;
    std::optional<std::string> start_date;
    std::optional<std::string> end_date;
    int priority = 0;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(UserAnimeListEntry, mal_id, title, url, images, type, episodes, status, watching_status, score, episodes_watched, is_rewatching, start_date, end_date, priority)
};

/**
 * @brief User manga list entry
 */
struct UserMangaListEntry {
    int mal_id = 0;
    std::string title;
    std::string url;
    Images images;
    std::optional<std::string> type;
    std::optional<int> chapters;
    std::optional<int> volumes;
    std::string status;
    int reading_status = 0;
    int score = 0;
    int chapters_read = 0;
    int volumes_read = 0;
    bool is_rereading = false;
    std::optional<std::string> start_date;
    std::optional<std::string> end_date;
    int priority = 0;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(UserMangaListEntry, mal_id, title, url, images, type, chapters, volumes, status, reading_status, score, chapters_read, volumes_read, is_rereading, start_date, end_date, priority)
};

/**
 * @brief User club membership
 */
struct UserClub {
    int mal_id = 0;
    std::string name;
    std::string url;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(UserClub, mal_id, name, url)
};

} // namespace jikan

#endif // JIKAN_TYPES_USER_HPP
