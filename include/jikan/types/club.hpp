#ifndef JIKAN_TYPES_CLUB_HPP
#define JIKAN_TYPES_CLUB_HPP

#include "common.hpp"
#include <string>
#include <vector>
#include <optional>

namespace jikan {

/**
 * @brief Club model
 */
struct Club {
    int mal_id = 0;
    std::string name;
    std::string url;
    Images images;
    int members = 0;
    std::string category;
    std::string created;
    std::string access;  // public, private, etc.
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(Club, mal_id, name, url, images, members, category, created, access)
};

/**
 * @brief Club member
 */
struct ClubMember {
    std::string username;
    std::string url;
    Images images;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(ClubMember, username, url, images)
};

/**
 * @brief Club staff member
 */
struct ClubStaff {
    std::string url;
    std::string username;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(ClubStaff, url, username)
};

/**
 * @brief Club relation to anime/manga/characters
 */
struct ClubRelation {
    int mal_id = 0;
    std::string type;
    std::string name;
    std::string url;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(ClubRelation, mal_id, type, name, url)
};

} // namespace jikan

#endif // JIKAN_TYPES_CLUB_HPP
