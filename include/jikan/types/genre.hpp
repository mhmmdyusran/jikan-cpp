#ifndef JIKAN_TYPES_GENRE_HPP
#define JIKAN_TYPES_GENRE_HPP

#include "common.hpp"
#include <string>

namespace jikan {

/**
 * @brief Genre model
 */
struct Genre {
    int mal_id = 0;
    std::string name;
    std::string url;
    int count = 0;  // Number of anime/manga with this genre
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(Genre, mal_id, name, url, count)
};

} // namespace jikan

#endif // JIKAN_TYPES_GENRE_HPP
