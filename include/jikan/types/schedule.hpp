#ifndef JIKAN_TYPES_SCHEDULE_HPP
#define JIKAN_TYPES_SCHEDULE_HPP

#include "common.hpp"
#include "anime.hpp"
#include <string>
#include <vector>

namespace jikan {

/**
 * @brief Watch episode release
 */
struct WatchEpisode {
    struct EntryInfo {
        int mal_id = 0;
        std::string url;
        Images images;
        std::string title;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(EntryInfo, mal_id, url, images, title)
    } entry;
    
    std::vector<struct EpisodeInfo> episodes;
    std::optional<std::string> region_locked;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(WatchEpisode, entry, episodes)
};

/**
 * @brief Episode info for watch
 */
struct EpisodeInfo {
    int mal_id = 0;
    std::string url;
    std::string title;
    bool premium = false;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(EpisodeInfo, mal_id, url, title, premium)
};

/**
 * @brief Watch promo
 */
struct WatchPromo {
    struct EntryInfo {
        int mal_id = 0;
        std::string url;
        Images images;
        std::string title;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(EntryInfo, mal_id, url, images, title)
    } entry;
    
    Trailer trailer;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(WatchPromo, entry, trailer)
};

/**
 * @brief Season info
 */
struct Season {
    int year = 0;
    std::vector<std::string> seasons;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(Season, year, seasons)
};

} // namespace jikan

#endif // JIKAN_TYPES_SCHEDULE_HPP
