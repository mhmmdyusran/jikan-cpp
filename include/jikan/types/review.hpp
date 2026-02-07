#ifndef JIKAN_TYPES_REVIEW_HPP
#define JIKAN_TYPES_REVIEW_HPP

#include "common.hpp"
#include <string>
#include <vector>
#include <optional>

namespace jikan {

/**
 * @brief Recent anime review (from /reviews/anime endpoint)
 */
struct RecentAnimeReview {
    int mal_id = 0;
    std::string url;
    std::string type;
    std::optional<std::string> reactions;
    std::string date;
    std::string review;
    int score = 0;
    std::vector<std::string> tags;
    bool is_spoiler = false;
    bool is_preliminary = false;
    std::optional<int> episodes_watched;
    
    struct Scores {
        int overall = 0;
        int story = 0;
        int animation = 0;
        int sound = 0;
        int character = 0;
        int enjoyment = 0;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(Scores, overall, story, animation, sound, character, enjoyment)
    } scores;
    
    struct EntryInfo {
        int mal_id = 0;
        std::string url;
        Images images;
        std::string title;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(EntryInfo, mal_id, url, images, title)
    } entry;
    
    struct UserInfo {
        std::string username;
        std::string url;
        Images images;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(UserInfo, username, url, images)
    } user;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(RecentAnimeReview, mal_id, url, type, date, review, score, tags, is_spoiler, is_preliminary, episodes_watched, scores, entry, user)
};

/**
 * @brief Recent manga review (from /reviews/manga endpoint)
 */
struct RecentMangaReview {
    int mal_id = 0;
    std::string url;
    std::string type;
    std::string date;
    std::string review;
    int score = 0;
    std::vector<std::string> tags;
    bool is_spoiler = false;
    bool is_preliminary = false;
    std::optional<int> chapters_read;
    
    struct Scores {
        int overall = 0;
        int story = 0;
        int art = 0;
        int character = 0;
        int enjoyment = 0;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(Scores, overall, story, art, character, enjoyment)
    } scores;
    
    struct EntryInfo {
        int mal_id = 0;
        std::string url;
        Images images;
        std::string title;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(EntryInfo, mal_id, url, images, title)
    } entry;
    
    struct UserInfo {
        std::string username;
        std::string url;
        Images images;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(UserInfo, username, url, images)
    } user;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(RecentMangaReview, mal_id, url, type, date, review, score, tags, is_spoiler, is_preliminary, chapters_read, scores, entry, user)
};

} // namespace jikan

#endif // JIKAN_TYPES_REVIEW_HPP
