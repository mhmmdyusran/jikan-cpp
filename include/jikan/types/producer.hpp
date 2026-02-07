#ifndef JIKAN_TYPES_PRODUCER_HPP
#define JIKAN_TYPES_PRODUCER_HPP

#include "common.hpp"
#include <string>
#include <vector>
#include <optional>

namespace jikan {

/**
 * @brief Producer/Studio model
 */
struct Producer {
    int mal_id = 0;
    std::string url;
    std::vector<Title> titles;
    Images images;
    int favorites = 0;
    int established_year = 0;
    std::optional<std::string> about;
    int count = 0;  // Number of anime produced
    
    // External links for full response
    std::vector<ExternalLink> external;
};

// JSON parsing for Producer
inline void from_json(const json& j, Producer& p) {
    if (j.contains("mal_id")) p.mal_id = j["mal_id"].get<int>();
    if (j.contains("url")) p.url = j["url"].get<std::string>();
    if (j.contains("titles")) p.titles = j["titles"].get<std::vector<Title>>();
    if (j.contains("images")) p.images = j["images"].get<Images>();
    if (j.contains("favorites")) p.favorites = j["favorites"].get<int>();
    if (j.contains("established") && !j["established"].is_null()) {
        // Parse year from date string
        std::string established = j["established"].get<std::string>();
        if (!established.empty()) {
            try {
                p.established_year = std::stoi(established.substr(0, 4));
            } catch (...) {}
        }
    }
    if (j.contains("about") && !j["about"].is_null()) 
        p.about = j["about"].get<std::string>();
    if (j.contains("count")) p.count = j["count"].get<int>();
    if (j.contains("external")) 
        p.external = j["external"].get<std::vector<ExternalLink>>();
}

} // namespace jikan

#endif // JIKAN_TYPES_PRODUCER_HPP
