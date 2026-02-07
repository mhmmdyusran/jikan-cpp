#ifndef JIKAN_TYPES_RECOMMENDATION_HPP
#define JIKAN_TYPES_RECOMMENDATION_HPP

#include "common.hpp"
#include <string>
#include <vector>

namespace jikan {

/**
 * @brief Entry in recommendation
 */
struct RecommendationEntry {
    int mal_id = 0;
    std::string url;
    Images images;
    std::string title;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(RecommendationEntry, mal_id, url, images, title)
};

/**
 * @brief Recent anime recommendation
 */
struct RecentAnimeRecommendation {
    std::string mal_id;  // String ID for recommendations
    std::vector<RecommendationEntry> entry;  // Usually 2 entries (source and recommended)
    std::optional<std::string> content;
    std::string date;
    
    struct UserInfo {
        std::string username;
        std::string url;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(UserInfo, username, url)
    } user;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(RecentAnimeRecommendation, mal_id, entry, content, date, user)
};

/**
 * @brief Recent manga recommendation
 */
struct RecentMangaRecommendation {
    std::string mal_id;  // String ID for recommendations
    std::vector<RecommendationEntry> entry;  // Usually 2 entries (source and recommended)
    std::optional<std::string> content;
    std::string date;
    
    struct UserInfo {
        std::string username;
        std::string url;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(UserInfo, username, url)
    } user;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(RecentMangaRecommendation, mal_id, entry, content, date, user)
};

} // namespace jikan

#endif // JIKAN_TYPES_RECOMMENDATION_HPP
