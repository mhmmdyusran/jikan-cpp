#ifndef JIKAN_TYPES_MANGA_HPP
#define JIKAN_TYPES_MANGA_HPP

#include "common.hpp"
#include <string>
#include <vector>
#include <optional>

namespace jikan {

/**
 * @brief Complete Manga model with all fields from Jikan API
 */
struct Manga {
    int mal_id = 0;
    std::string url;
    Images images;
    bool approved = false;
    std::vector<Title> titles;
    std::string title;
    std::optional<std::string> title_english;
    std::optional<std::string> title_japanese;
    std::vector<std::string> title_synonyms;
    std::optional<std::string> type;           // Manga, Novel, Light Novel, One-shot, Doujinshi, Manhwa, Manhua
    std::optional<int> chapters;
    std::optional<int> volumes;
    std::optional<std::string> status;         // Publishing, Finished, On Hiatus, Discontinued
    bool publishing = false;
    DateRange published;
    std::optional<double> score;
    std::optional<int> scored_by;
    std::optional<int> rank;
    std::optional<int> popularity;
    int members = 0;
    int favorites = 0;
    std::optional<std::string> synopsis;
    std::optional<std::string> background;
    std::vector<MalUrl> authors;
    std::vector<MalUrl> serializations;
    std::vector<MalUrl> genres;
    std::vector<MalUrl> explicit_genres;
    std::vector<MalUrl> themes;
    std::vector<MalUrl> demographics;
    
    // Additional fields for full response
    std::vector<Relation> relations;
    std::vector<ExternalLink> external;
};

// JSON parsing
inline void from_json(const json& j, Manga& m) {
    if (j.contains("mal_id")) m.mal_id = j["mal_id"].get<int>();
    if (j.contains("url")) m.url = j["url"].get<std::string>();
    if (j.contains("images")) m.images = j["images"].get<Images>();
    if (j.contains("approved")) m.approved = j["approved"].get<bool>();
    if (j.contains("titles")) m.titles = j["titles"].get<std::vector<Title>>();
    if (j.contains("title")) m.title = j["title"].get<std::string>();
    if (j.contains("title_english") && !j["title_english"].is_null()) 
        m.title_english = j["title_english"].get<std::string>();
    if (j.contains("title_japanese") && !j["title_japanese"].is_null()) 
        m.title_japanese = j["title_japanese"].get<std::string>();
    if (j.contains("title_synonyms")) m.title_synonyms = j["title_synonyms"].get<std::vector<std::string>>();
    if (j.contains("type") && !j["type"].is_null()) m.type = j["type"].get<std::string>();
    if (j.contains("chapters") && !j["chapters"].is_null()) m.chapters = j["chapters"].get<int>();
    if (j.contains("volumes") && !j["volumes"].is_null()) m.volumes = j["volumes"].get<int>();
    if (j.contains("status") && !j["status"].is_null()) m.status = j["status"].get<std::string>();
    if (j.contains("publishing")) m.publishing = j["publishing"].get<bool>();
    if (j.contains("published")) m.published = j["published"].get<DateRange>();
    if (j.contains("score") && !j["score"].is_null()) m.score = j["score"].get<double>();
    if (j.contains("scored_by") && !j["scored_by"].is_null()) m.scored_by = j["scored_by"].get<int>();
    if (j.contains("rank") && !j["rank"].is_null()) m.rank = j["rank"].get<int>();
    if (j.contains("popularity") && !j["popularity"].is_null()) m.popularity = j["popularity"].get<int>();
    if (j.contains("members")) m.members = j["members"].get<int>();
    if (j.contains("favorites")) m.favorites = j["favorites"].get<int>();
    if (j.contains("synopsis") && !j["synopsis"].is_null()) m.synopsis = j["synopsis"].get<std::string>();
    if (j.contains("background") && !j["background"].is_null()) m.background = j["background"].get<std::string>();
    if (j.contains("authors")) m.authors = j["authors"].get<std::vector<MalUrl>>();
    if (j.contains("serializations")) m.serializations = j["serializations"].get<std::vector<MalUrl>>();
    if (j.contains("genres")) m.genres = j["genres"].get<std::vector<MalUrl>>();
    if (j.contains("explicit_genres")) m.explicit_genres = j["explicit_genres"].get<std::vector<MalUrl>>();
    if (j.contains("themes")) m.themes = j["themes"].get<std::vector<MalUrl>>();
    if (j.contains("demographics")) m.demographics = j["demographics"].get<std::vector<MalUrl>>();
    if (j.contains("relations")) m.relations = j["relations"].get<std::vector<Relation>>();
    if (j.contains("external")) m.external = j["external"].get<std::vector<ExternalLink>>();
}

/**
 * @brief Manga statistics
 */
struct MangaStatistics {
    int reading = 0;
    int completed = 0;
    int on_hold = 0;
    int dropped = 0;
    int plan_to_read = 0;
    int total = 0;
    
    struct Score {
        int score = 0;
        int votes = 0;
        double percentage = 0.0;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(Score, score, votes, percentage)
    };
    std::vector<Score> scores;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(MangaStatistics, reading, completed, on_hold, dropped, plan_to_read, total, scores)
};

/**
 * @brief Manga character with role
 */
struct MangaCharacter {
    struct CharacterInfo {
        int mal_id = 0;
        std::string url;
        Images images;
        std::string name;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(CharacterInfo, mal_id, url, images, name)
    } character;
    
    std::string role;  // Main, Supporting
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(MangaCharacter, character, role)
};

/**
 * @brief Manga news article
 */
struct MangaNews {
    int mal_id = 0;
    std::string url;
    std::string title;
    std::string date;
    std::string author_username;
    std::string author_url;
    std::optional<std::string> forum_url;
    Images images;
    int comments = 0;
    std::optional<std::string> excerpt;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(MangaNews, mal_id, url, title, date, author_username, author_url, forum_url, images, comments, excerpt)
};

/**
 * @brief Manga recommendation
 */
struct MangaRecommendation {
    struct Entry {
        int mal_id = 0;
        std::string url;
        Images images;
        std::string title;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(Entry, mal_id, url, images, title)
    } entry;
    
    std::string url;
    int votes = 0;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(MangaRecommendation, entry, url, votes)
};

/**
 * @brief Manga user update
 */
struct MangaUserUpdate {
    struct User {
        std::string username;
        std::string url;
        Images images;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(User, username, url, images)
    } user;
    
    std::optional<int> score;
    std::string status;
    std::optional<int> chapters_read;
    std::optional<int> chapters_total;
    std::optional<int> volumes_read;
    std::optional<int> volumes_total;
    std::string date;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(MangaUserUpdate, user, score, status, chapters_read, chapters_total, volumes_read, volumes_total, date)
};

/**
 * @brief Manga review
 */
struct MangaReview {
    int mal_id = 0;
    std::string url;
    std::string type;
    std::string date;
    std::string review;
    int score = 0;
    
    struct Scores {
        int overall = 0;
        int story = 0;
        int art = 0;
        int character = 0;
        int enjoyment = 0;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(Scores, overall, story, art, character, enjoyment)
    } scores;
    
    struct User {
        std::string username;
        std::string url;
        Images images;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(User, username, url, images)
    } user;
    
    bool is_spoiler = false;
    bool is_preliminary = false;
    std::optional<int> chapters_read;
    std::vector<std::string> tags;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(MangaReview, mal_id, url, type, date, review, score, scores, user, is_spoiler, is_preliminary, chapters_read, tags)
};

} // namespace jikan

#endif // JIKAN_TYPES_MANGA_HPP
