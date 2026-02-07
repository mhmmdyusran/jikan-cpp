#ifndef JIKAN_TYPES_MAGAZINE_HPP
#define JIKAN_TYPES_MAGAZINE_HPP

#include "common.hpp"
#include <string>

namespace jikan {

/**
 * @brief Magazine/Serialization model
 */
struct Magazine {
    int mal_id = 0;
    std::string name;
    std::string url;
    int count = 0;  // Number of manga published
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(Magazine, mal_id, name, url, count)
};

} // namespace jikan

#endif // JIKAN_TYPES_MAGAZINE_HPP
