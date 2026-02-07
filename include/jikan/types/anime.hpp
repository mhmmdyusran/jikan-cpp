#ifndef JIKAN_TYPES_ANIME_HPP
#define JIKAN_TYPES_ANIME_HPP

#include "common.hpp"
#include <string>
#include <vector>
#include <optional>

namespace jikan {

/**
 * @brief Complete Anime model with all fields from Jikan API
 */
struct Anime {
    int mal_id = 0;
    std::string url;
    Images images;
    Trailer trailer;
    bool approved = false;
    std::vector<Title> titles;
    std::string title;
    std::optional<std::string> title_english;
    std::optional<std::string> title_japanese;
    std::vector<std::string> title_synonyms;
    std::optional<std::string> type;           // TV, Movie, OVA, Special, ONA, Music
    std::optional<std::string> source;         // Original, Manga, Light novel, etc.
    std::optional<int> episodes;
    std::optional<std::string> status;         // Airing, Complete, Upcoming
    bool airing = false;
    DateRange aired;
    std::optional<std::string> duration;
    std::optional<std::string> rating;         // G, PG, PG-13, R, R+, Rx
    std::optional<double> score;
    std::optional<int> scored_by;
    std::optional<int> rank;
    std::optional<int> popularity;
    int members = 0;
    int favorites = 0;
    std::optional<std::string> synopsis;
    std::optional<std::string> background;
    std::optional<std::string> season;
    std::optional<int> year;
    Broadcast broadcast;
    std::vector<MalUrl> producers;
    std::vector<MalUrl> licensors;
    std::vector<MalUrl> studios;
    std::vector<MalUrl> genres;
    std::vector<MalUrl> explicit_genres;
    std::vector<MalUrl> themes;
    std::vector<MalUrl> demographics;
    
    // Additional fields for full response
    std::vector<Relation> relations;
    ThemeSongs theme;
    std::vector<ExternalLink> external;
    std::vector<StreamingLink> streaming;
};

// JSON parsing
inline void from_json(const json& j, Anime& a) {
    if (j.contains("mal_id")) a.mal_id = j["mal_id"].get<int>();
    if (j.contains("url")) a.url = j["url"].get<std::string>();
    if (j.contains("images")) a.images = j["images"].get<Images>();
    if (j.contains("trailer") && !j["trailer"].is_null()) a.trailer = j["trailer"].get<Trailer>();
    if (j.contains("approved")) a.approved = j["approved"].get<bool>();
    if (j.contains("titles")) a.titles = j["titles"].get<std::vector<Title>>();
    if (j.contains("title")) a.title = j["title"].get<std::string>();
    if (j.contains("title_english") && !j["title_english"].is_null()) 
        a.title_english = j["title_english"].get<std::string>();
    if (j.contains("title_japanese") && !j["title_japanese"].is_null()) 
        a.title_japanese = j["title_japanese"].get<std::string>();
    if (j.contains("title_synonyms")) a.title_synonyms = j["title_synonyms"].get<std::vector<std::string>>();
    if (j.contains("type") && !j["type"].is_null()) a.type = j["type"].get<std::string>();
    if (j.contains("source") && !j["source"].is_null()) a.source = j["source"].get<std::string>();
    if (j.contains("episodes") && !j["episodes"].is_null()) a.episodes = j["episodes"].get<int>();
    if (j.contains("status") && !j["status"].is_null()) a.status = j["status"].get<std::string>();
    if (j.contains("airing")) a.airing = j["airing"].get<bool>();
    if (j.contains("aired")) a.aired = j["aired"].get<DateRange>();
    if (j.contains("duration") && !j["duration"].is_null()) a.duration = j["duration"].get<std::string>();
    if (j.contains("rating") && !j["rating"].is_null()) a.rating = j["rating"].get<std::string>();
    if (j.contains("score") && !j["score"].is_null()) a.score = j["score"].get<double>();
    if (j.contains("scored_by") && !j["scored_by"].is_null()) a.scored_by = j["scored_by"].get<int>();
    if (j.contains("rank") && !j["rank"].is_null()) a.rank = j["rank"].get<int>();
    if (j.contains("popularity") && !j["popularity"].is_null()) a.popularity = j["popularity"].get<int>();
    if (j.contains("members")) a.members = j["members"].get<int>();
    if (j.contains("favorites")) a.favorites = j["favorites"].get<int>();
    if (j.contains("synopsis") && !j["synopsis"].is_null()) a.synopsis = j["synopsis"].get<std::string>();
    if (j.contains("background") && !j["background"].is_null()) a.background = j["background"].get<std::string>();
    if (j.contains("season") && !j["season"].is_null()) a.season = j["season"].get<std::string>();
    if (j.contains("year") && !j["year"].is_null()) a.year = j["year"].get<int>();
    if (j.contains("broadcast") && !j["broadcast"].is_null()) a.broadcast = j["broadcast"].get<Broadcast>();
    if (j.contains("producers")) a.producers = j["producers"].get<std::vector<MalUrl>>();
    if (j.contains("licensors")) a.licensors = j["licensors"].get<std::vector<MalUrl>>();
    if (j.contains("studios")) a.studios = j["studios"].get<std::vector<MalUrl>>();
    if (j.contains("genres")) a.genres = j["genres"].get<std::vector<MalUrl>>();
    if (j.contains("explicit_genres")) a.explicit_genres = j["explicit_genres"].get<std::vector<MalUrl>>();
    if (j.contains("themes")) a.themes = j["themes"].get<std::vector<MalUrl>>();
    if (j.contains("demographics")) a.demographics = j["demographics"].get<std::vector<MalUrl>>();
    if (j.contains("relations")) a.relations = j["relations"].get<std::vector<Relation>>();
    if (j.contains("theme")) a.theme = j["theme"].get<ThemeSongs>();
    if (j.contains("external")) a.external = j["external"].get<std::vector<ExternalLink>>();
    if (j.contains("streaming")) a.streaming = j["streaming"].get<std::vector<StreamingLink>>();
}

/**
 * @brief Anime statistics
 */
struct AnimeStatistics {
    int watching = 0;
    int completed = 0;
    int on_hold = 0;
    int dropped = 0;
    int plan_to_watch = 0;
    int total = 0;
    
    struct Score {
        int score = 0;
        int votes = 0;
        double percentage = 0.0;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(Score, score, votes, percentage)
    };
    std::vector<Score> scores;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(AnimeStatistics, watching, completed, on_hold, dropped, plan_to_watch, total, scores)
};

/**
 * @brief Anime episode
 */
struct AnimeEpisode {
    int mal_id = 0;
    std::string url;
    std::string title;
    std::optional<std::string> title_japanese;
    std::optional<std::string> title_romanji;
    std::optional<int> duration;
    std::optional<std::string> aired;
    bool filler = false;
    bool recap = false;
    std::optional<std::string> forum_url;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(AnimeEpisode, mal_id, url, title, title_japanese, title_romanji, duration, aired, filler, recap, forum_url)
};

/**
 * @brief Anime character with role info
 */
struct AnimeCharacter {
    struct CharacterInfo {
        int mal_id = 0;
        std::string url;
        Images images;
        std::string name;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(CharacterInfo, mal_id, url, images, name)
    } character;
    
    std::string role;  // Main, Supporting
    int favorites = 0;
    
    struct VoiceActor {
        struct PersonInfo {
            int mal_id = 0;
            std::string url;
            Images images;
            std::string name;
            
            NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(PersonInfo, mal_id, url, images, name)
        } person;
        std::string language;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(VoiceActor, person, language)
    };
    std::vector<VoiceActor> voice_actors;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(AnimeCharacter, character, role, favorites, voice_actors)
};

/**
 * @brief Anime staff member
 */
struct AnimeStaff {
    struct PersonInfo {
        int mal_id = 0;
        std::string url;
        Images images;
        std::string name;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(PersonInfo, mal_id, url, images, name)
    } person;
    
    std::vector<std::string> positions;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(AnimeStaff, person, positions)
};

/**
 * @brief Anime news article
 */
struct AnimeNews {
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
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(AnimeNews, mal_id, url, title, date, author_username, author_url, forum_url, images, comments, excerpt)
};

/**
 * @brief Forum topic
 */
struct ForumTopic {
    int mal_id = 0;
    std::string url;
    std::string title;
    std::string date;
    std::string author_username;
    std::string author_url;
    int comments = 0;
    
    struct LastComment {
        std::string url;
        std::string author_username;
        std::string author_url;
        std::optional<std::string> date;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(LastComment, url, author_username, author_url, date)
    } last_comment;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(ForumTopic, mal_id, url, title, date, author_username, author_url, comments, last_comment)
};

/**
 * @brief Video (promo, music video, etc.)
 */
struct AnimeVideo {
    std::string title;
    Trailer trailer;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(AnimeVideo, title, trailer)
};

/**
 * @brief Video episode
 */
struct VideoEpisode {
    int mal_id = 0;
    std::string title;
    std::optional<int> episode;
    std::string url;
    Images images;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(VideoEpisode, mal_id, title, episode, url, images)
};

/**
 * @brief Videos response
 */
struct AnimeVideos {
    std::vector<AnimeVideo> promo;
    std::vector<VideoEpisode> episodes;
    std::vector<AnimeVideo> music_videos;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(AnimeVideos, promo, episodes, music_videos)
};

/**
 * @brief Picture
 */
struct Picture {
    ImageUrls jpg;
    ImageUrls webp;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(Picture, jpg, webp)
};

/**
 * @brief Recommendation
 */
struct AnimeRecommendation {
    struct Entry {
        int mal_id = 0;
        std::string url;
        Images images;
        std::string title;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(Entry, mal_id, url, images, title)
    } entry;
    
    std::string url;
    int votes = 0;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(AnimeRecommendation, entry, url, votes)
};

/**
 * @brief User update
 */
struct AnimeUserUpdate {
    struct User {
        std::string username;
        std::string url;
        Images images;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(User, username, url, images)
    } user;
    
    std::optional<int> score;
    std::string status;
    std::optional<int> episodes_seen;
    std::optional<int> episodes_total;
    std::string date;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(AnimeUserUpdate, user, score, status, episodes_seen, episodes_total, date)
};

/**
 * @brief Review
 */
struct AnimeReview {
    int mal_id = 0;
    std::string url;
    std::string type;
    std::string date;
    std::string review;
    int score = 0;
    
    struct Scores {
        int overall = 0;
        int story = 0;
        int animation = 0;
        int sound = 0;
        int character = 0;
        int enjoyment = 0;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(Scores, overall, story, animation, sound, character, enjoyment)
    } scores;
    
    struct User {
        std::string username;
        std::string url;
        Images images;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(User, username, url, images)
    } user;
    
    bool is_spoiler = false;
    bool is_preliminary = false;
    std::optional<int> episodes_watched;
    std::vector<std::string> tags;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(AnimeReview, mal_id, url, type, date, review, score, scores, user, is_spoiler, is_preliminary, episodes_watched, tags)
};

/**
 * @brief More info text
 */
struct MoreInfo {
    std::optional<std::string> moreinfo;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(MoreInfo, moreinfo)
};

} // namespace jikan

#endif // JIKAN_TYPES_ANIME_HPP
