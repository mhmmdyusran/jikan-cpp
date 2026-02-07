#ifndef JIKAN_TYPES_CHARACTER_HPP
#define JIKAN_TYPES_CHARACTER_HPP

#include "common.hpp"
#include <string>
#include <vector>
#include <optional>

namespace jikan {

/**
 * @brief Complete Character model with all fields from Jikan API
 */
struct Character {
    int mal_id = 0;
    std::string url;
    Images images;
    std::string name;
    std::optional<std::string> name_kanji;
    std::vector<std::string> nicknames;
    int favorites = 0;
    std::optional<std::string> about;
    
    // Full response additional fields
    std::vector<struct CharacterAnimeAppearance> anime;
    std::vector<struct CharacterMangaAppearance> manga;
    std::vector<struct CharacterVoice> voices;
};

/**
 * @brief Character's anime appearance
 */
struct CharacterAnimeAppearance {
    std::string role;
    
    struct AnimeInfo {
        int mal_id = 0;
        std::string url;
        Images images;
        std::string title;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(AnimeInfo, mal_id, url, images, title)
    } anime;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(CharacterAnimeAppearance, role, anime)
};

/**
 * @brief Character's manga appearance
 */
struct CharacterMangaAppearance {
    std::string role;
    
    struct MangaInfo {
        int mal_id = 0;
        std::string url;
        Images images;
        std::string title;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(MangaInfo, mal_id, url, images, title)
    } manga;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(CharacterMangaAppearance, role, manga)
};

/**
 * @brief Character's voice actor
 */
struct CharacterVoice {
    std::string language;
    
    struct PersonInfo {
        int mal_id = 0;
        std::string url;
        Images images;
        std::string name;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(PersonInfo, mal_id, url, images, name)
    } person;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(CharacterVoice, language, person)
};

// JSON parsing for Character
inline void from_json(const json& j, Character& c) {
    if (j.contains("mal_id")) c.mal_id = j["mal_id"].get<int>();
    if (j.contains("url")) c.url = j["url"].get<std::string>();
    if (j.contains("images")) c.images = j["images"].get<Images>();
    if (j.contains("name")) c.name = j["name"].get<std::string>();
    if (j.contains("name_kanji") && !j["name_kanji"].is_null()) 
        c.name_kanji = j["name_kanji"].get<std::string>();
    if (j.contains("nicknames")) c.nicknames = j["nicknames"].get<std::vector<std::string>>();
    if (j.contains("favorites")) c.favorites = j["favorites"].get<int>();
    if (j.contains("about") && !j["about"].is_null()) 
        c.about = j["about"].get<std::string>();
    if (j.contains("anime")) c.anime = j["anime"].get<std::vector<CharacterAnimeAppearance>>();
    if (j.contains("manga")) c.manga = j["manga"].get<std::vector<CharacterMangaAppearance>>();
    if (j.contains("voices")) c.voices = j["voices"].get<std::vector<CharacterVoice>>();
}

/**
 * @brief Character picture
 */
struct CharacterPicture {
    ImageUrls jpg;
    ImageUrls webp;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(CharacterPicture, jpg, webp)
};

} // namespace jikan

#endif // JIKAN_TYPES_CHARACTER_HPP
