#ifndef JIKAN_TYPES_COMMON_HPP
#define JIKAN_TYPES_COMMON_HPP

#include <string>
#include <vector>
#include <optional>
#include <nlohmann/json.hpp>

namespace jikan {

// Forward declarations for JSON parsing
using json = nlohmann::json;

// Helper to safely get a string (returns empty string if null)
inline std::string safe_string(const json& j, const std::string& key) {
    if (j.contains(key) && !j[key].is_null()) {
        return j[key].get<std::string>();
    }
    return "";
}

// Helper to safely get optional string
inline std::optional<std::string> safe_optional_string(const json& j, const std::string& key) {
    if (j.contains(key) && !j[key].is_null()) {
        return j[key].get<std::string>();
    }
    return std::nullopt;
}

// Helper to safely get int with default
inline int safe_int(const json& j, const std::string& key, int def = 0) {
    if (j.contains(key) && !j[key].is_null()) {
        return j[key].get<int>();
    }
    return def;
}

/**
 * @brief Image URLs in different sizes
 */
struct ImageUrls {
    std::string image_url;
    std::string small_image_url;
    std::string large_image_url;
    
    friend void from_json(const json& j, ImageUrls& i) {
        i.image_url = safe_string(j, "image_url");
        i.small_image_url = safe_string(j, "small_image_url");
        i.large_image_url = safe_string(j, "large_image_url");
    }
    
    friend void to_json(json& j, const ImageUrls& i) {
        j = json{{"image_url", i.image_url}, {"small_image_url", i.small_image_url}, {"large_image_url", i.large_image_url}};
    }
};

/**
 * @brief Complete image set (JPG and WebP formats)
 */
struct Images {
    ImageUrls jpg;
    ImageUrls webp;
    
    friend void from_json(const json& j, Images& i) {
        if (j.contains("jpg") && !j["jpg"].is_null()) i.jpg = j["jpg"].get<ImageUrls>();
        if (j.contains("webp") && !j["webp"].is_null()) i.webp = j["webp"].get<ImageUrls>();
    }
    
    friend void to_json(json& j, const Images& i) {
        j = json{{"jpg", i.jpg}, {"webp", i.webp}};
    }
};

/**
 * @brief Trailer information
 */
struct Trailer {
    std::optional<std::string> youtube_id;
    std::optional<std::string> url;
    std::optional<std::string> embed_url;
    ImageUrls images;
    
    friend void from_json(const json& j, Trailer& t) {
        t.youtube_id = safe_optional_string(j, "youtube_id");
        t.url = safe_optional_string(j, "url");
        t.embed_url = safe_optional_string(j, "embed_url");
        if (j.contains("images") && !j["images"].is_null()) {
            t.images = j["images"].get<ImageUrls>();
        }
    }
    
    friend void to_json(json& j, const Trailer& t) {
        j = json{};
        if (t.youtube_id) j["youtube_id"] = *t.youtube_id;
        if (t.url) j["url"] = *t.url;
        if (t.embed_url) j["embed_url"] = *t.embed_url;
        j["images"] = t.images;
    }
};

/**
 * @brief Title with type
 */
struct Title {
    std::string type;
    std::string title;
    
    friend void from_json(const json& j, Title& t) {
        t.type = safe_string(j, "type");
        t.title = safe_string(j, "title");
    }
    
    friend void to_json(json& j, const Title& t) {
        j = json{{"type", t.type}, {"title", t.title}};
    }
};

/**
 * @brief Date property
 */
struct DateProp {
    std::optional<int> day;
    std::optional<int> month;
    std::optional<int> year;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(DateProp, day, month, year)
};

/**
 * @brief Date range with from/to
 */
struct DateRange {
    std::optional<std::string> from;
    std::optional<std::string> to;
    DateProp prop_from;
    DateProp prop_to;
    std::optional<std::string> string;
    
    // Custom JSON parsing due to nested "prop" object
    friend void from_json(const json& j, DateRange& d) {
        d.from = safe_optional_string(j, "from");
        d.to = safe_optional_string(j, "to");
        if (j.contains("prop") && !j["prop"].is_null()) {
            if (j["prop"].contains("from") && !j["prop"]["from"].is_null()) {
                d.prop_from = j["prop"]["from"].get<DateProp>();
            }
            if (j["prop"].contains("to") && !j["prop"]["to"].is_null()) {
                d.prop_to = j["prop"]["to"].get<DateProp>();
            }
        }
        d.string = safe_optional_string(j, "string");
    }
    
    friend void to_json(json& j, const DateRange& d) {
        j = json{};
        if (d.from) j["from"] = *d.from;
        if (d.to) j["to"] = *d.to;
        j["prop"]["from"] = d.prop_from;
        j["prop"]["to"] = d.prop_to;
        if (d.string) j["string"] = *d.string;
    }
};

/**
 * @brief Broadcast time information
 */
struct Broadcast {
    std::optional<std::string> day;
    std::optional<std::string> time;
    std::optional<std::string> timezone;
    std::optional<std::string> string;
    
    friend void from_json(const json& j, Broadcast& b) {
        b.day = safe_optional_string(j, "day");
        b.time = safe_optional_string(j, "time");
        b.timezone = safe_optional_string(j, "timezone");
        b.string = safe_optional_string(j, "string");
    }
    
    friend void to_json(json& j, const Broadcast& b) {
        j = json{};
        if (b.day) j["day"] = *b.day;
        if (b.time) j["time"] = *b.time;
        if (b.timezone) j["timezone"] = *b.timezone;
        if (b.string) j["string"] = *b.string;
    }
};

/**
 * @brief MAL URL reference (used for genres, producers, etc.)
 */
struct MalUrl {
    int mal_id = 0;
    std::string type;
    std::string name;
    std::string url;
    
    friend void from_json(const json& j, MalUrl& m) {
        m.mal_id = safe_int(j, "mal_id", 0);
        m.type = safe_string(j, "type");
        m.name = safe_string(j, "name");
        m.url = safe_string(j, "url");
    }
    
    friend void to_json(json& j, const MalUrl& m) {
        j = json{{"mal_id", m.mal_id}, {"type", m.type}, {"name", m.name}, {"url", m.url}};
    }
};

/**
 * @brief Pagination information
 */
struct Pagination {
    int last_visible_page = 1;
    bool has_next_page = false;
    int current_page = 1;
    
    struct Items {
        int count = 0;
        int total = 0;
        int per_page = 25;
        
        NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(Items, count, total, per_page)
    } items;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(Pagination, last_visible_page, has_next_page, current_page, items)
};

/**
 * @brief External link
 */
struct ExternalLink {
    std::string name;
    std::string url;
    
    friend void from_json(const json& j, ExternalLink& e) {
        e.name = safe_string(j, "name");
        e.url = safe_string(j, "url");
    }
    
    friend void to_json(json& j, const ExternalLink& e) {
        j = json{{"name", e.name}, {"url", e.url}};
    }
};

/**
 * @brief Streaming link
 */
struct StreamingLink {
    std::string name;
    std::string url;
    
    friend void from_json(const json& j, StreamingLink& s) {
        s.name = safe_string(j, "name");
        s.url = safe_string(j, "url");
    }
    
    friend void to_json(json& j, const StreamingLink& s) {
        j = json{{"name", s.name}, {"url", s.url}};
    }
};

/**
 * @brief Relation between anime/manga
 */
struct Relation {
    std::string relation;
    std::vector<MalUrl> entry;
    
    friend void from_json(const json& j, Relation& r) {
        r.relation = safe_string(j, "relation");
        if (j.contains("entry") && j["entry"].is_array()) {
            r.entry = j["entry"].get<std::vector<MalUrl>>();
        }
    }
    
    friend void to_json(json& j, const Relation& r) {
        j = json{{"relation", r.relation}, {"entry", r.entry}};
    }
};

/**
 * @brief Theme songs (opening/ending)
 */
struct ThemeSongs {
    std::vector<std::string> openings;
    std::vector<std::string> endings;
    
    NLOHMANN_DEFINE_TYPE_INTRUSIVE_WITH_DEFAULT(ThemeSongs, openings, endings)
};

/**
 * @brief Generic API response wrapper
 */
template<typename T>
struct ApiResponse {
    T data;
    Pagination pagination;
};

template<typename T>
void from_json(const json& j, ApiResponse<T>& r) {
    if (j.contains("data")) {
        r.data = j["data"].get<T>();
    }
    if (j.contains("pagination")) {
        r.pagination = j["pagination"].get<Pagination>();
    }
}

/**
 * @brief Single item API response
 */
template<typename T>
struct SingleResponse {
    T data;
};

template<typename T>
void from_json(const json& j, SingleResponse<T>& r) {
    if (j.contains("data")) {
        r.data = j["data"].get<T>();
    }
}

} // namespace jikan

#endif // JIKAN_TYPES_COMMON_HPP
