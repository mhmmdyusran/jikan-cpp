#ifndef JIKAN_TYPES_PERSON_HPP
#define JIKAN_TYPES_PERSON_HPP

#include "common.hpp"
#include <string>
#include <vector>
#include <optional>

namespace jikan {

/**
 * @brief Complete Person model (voice actors, staff, etc.)
 */
struct Person {
    int mal_id = 0;
    std::string url;
    std::optional<std::string> website_url;
    Images images;
    std::string name;
    std::optional<std::string> given_name;
    std::optional<std::string> family_name;
    std::vector<std::string> alternate_names;
    std::optional<std::string> birthday;
    int favorites = 0;
    std::optional<std::string> about;
    
    // Full response additional fields
    std::vector<struct PersonAnimeRole> anime;
    std::vector<struct PersonMangaRole> manga;
    std::vector<struct PersonVoiceRole> voices;
};

/**
 * @brief Person's anime staff role
 */
struct PersonAnimeRole {
    std::string position;
    
    struct AnimeInfo {
        int mal_id = 0;
        std::string url;
        Images images;
        std::string title;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(AnimeInfo, mal_id, url, images, title)
    } anime;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(PersonAnimeRole, position, anime)
};

/**
 * @brief Person's manga work
 */
struct PersonMangaRole {
    std::string position;
    
    struct MangaInfo {
        int mal_id = 0;
        std::string url;
        Images images;
        std::string title;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(MangaInfo, mal_id, url, images, title)
    } manga;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(PersonMangaRole, position, manga)
};

/**
 * @brief Person's voice acting role
 */
struct PersonVoiceRole {
    std::string role;  // Main, Supporting
    
    struct AnimeInfo {
        int mal_id = 0;
        std::string url;
        Images images;
        std::string title;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(AnimeInfo, mal_id, url, images, title)
    } anime;
    
    struct CharacterInfo {
        int mal_id = 0;
        std::string url;
        Images images;
        std::string name;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(CharacterInfo, mal_id, url, images, name)
    } character;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(PersonVoiceRole, role, anime, character)
};

// JSON parsing for Person
inline void from_json(const json& j, Person& p) {
    if (j.contains("mal_id")) p.mal_id = j["mal_id"].get<int>();
    if (j.contains("url")) p.url = j["url"].get<std::string>();
    if (j.contains("website_url") && !j["website_url"].is_null()) 
        p.website_url = j["website_url"].get<std::string>();
    if (j.contains("images")) p.images = j["images"].get<Images>();
    if (j.contains("name")) p.name = j["name"].get<std::string>();
    if (j.contains("given_name") && !j["given_name"].is_null()) 
        p.given_name = j["given_name"].get<std::string>();
    if (j.contains("family_name") && !j["family_name"].is_null()) 
        p.family_name = j["family_name"].get<std::string>();
    if (j.contains("alternate_names")) 
        p.alternate_names = j["alternate_names"].get<std::vector<std::string>>();
    if (j.contains("birthday") && !j["birthday"].is_null()) 
        p.birthday = j["birthday"].get<std::string>();
    if (j.contains("favorites")) p.favorites = j["favorites"].get<int>();
    if (j.contains("about") && !j["about"].is_null()) 
        p.about = j["about"].get<std::string>();
    if (j.contains("anime")) p.anime = j["anime"].get<std::vector<PersonAnimeRole>>();
    if (j.contains("manga")) p.manga = j["manga"].get<std::vector<PersonMangaRole>>();
    if (j.contains("voices")) p.voices = j["voices"].get<std::vector<PersonVoiceRole>>();
}

/**
 * @brief Person picture
 */
struct PersonPicture {
    ImageUrls jpg;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(PersonPicture, jpg)
};

} // namespace jikan

#endif // JIKAN_TYPES_PERSON_HPP
