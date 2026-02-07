/**
 * @file test_json_parsing.cpp
 * @brief Unit tests for JSON parsing of data models
 */

#include "jikan/types/common.hpp"
#include "jikan/types/anime.hpp"
#include "jikan/types/manga.hpp"
#include "jikan/types/character.hpp"
#include "jikan/types/genre.hpp"

// Test MalUrl parsing
TEST(JsonParsing_MalUrl) {
    nlohmann::json j = {
        {"mal_id", 1},
        {"type", "anime"},
        {"name", "Test Anime"},
        {"url", "https://myanimelist.net/anime/1"}
    };
    
    jikan::MalUrl url = j.get<jikan::MalUrl>();
    ASSERT_EQ(url.mal_id, 1);
    ASSERT_EQ(url.type, "anime");
    ASSERT_EQ(url.name, "Test Anime");
    ASSERT_EQ(url.url, "https://myanimelist.net/anime/1");
    
    return true;
}

// Test ImageUrls parsing
TEST(JsonParsing_ImageUrls) {
    nlohmann::json j = {
        {"image_url", "https://example.com/image.jpg"},
        {"small_image_url", "https://example.com/small.jpg"},
        {"large_image_url", "https://example.com/large.jpg"}
    };
    
    jikan::ImageUrls urls = j.get<jikan::ImageUrls>();
    ASSERT_EQ(urls.image_url, "https://example.com/image.jpg");
    ASSERT_EQ(urls.small_image_url, "https://example.com/small.jpg");
    
    return true;
}

// Test Title parsing
TEST(JsonParsing_Title) {
    nlohmann::json j = {
        {"type", "Default"},
        {"title", "Test Title"}
    };
    
    jikan::Title title = j.get<jikan::Title>();
    ASSERT_EQ(title.type, "Default");
    ASSERT_EQ(title.title, "Test Title");
    
    return true;
}

// Test Pagination parsing
TEST(JsonParsing_Pagination) {
    nlohmann::json j = {
        {"last_visible_page", 10},
        {"has_next_page", true},
        {"current_page", 1},
        {"items", {
            {"count", 25},
            {"total", 250},
            {"per_page", 25}
        }}
    };
    
    jikan::Pagination pagination = j.get<jikan::Pagination>();
    ASSERT_EQ(pagination.last_visible_page, 10);
    ASSERT(pagination.has_next_page);
    ASSERT_EQ(pagination.current_page, 1);
    ASSERT_EQ(pagination.items.total, 250);
    
    return true;
}

// Test Anime parsing with minimal fields
TEST(JsonParsing_AnimeMinimal) {
    nlohmann::json j = {
        {"mal_id", 1},
        {"url", "https://myanimelist.net/anime/1"},
        {"title", "Cowboy Bebop"},
        {"approved", true},
        {"airing", false},
        {"members", 1000000},
        {"favorites", 50000},
        {"images", {
            {"jpg", {
                {"image_url", "https://example.com/image.jpg"},
                {"small_image_url", ""},
                {"large_image_url", ""}
            }},
            {"webp", {
                {"image_url", ""},
                {"small_image_url", ""},
                {"large_image_url", ""}
            }}
        }},
        {"titles", nlohmann::json::array()},
        {"title_synonyms", nlohmann::json::array()},
        {"producers", nlohmann::json::array()},
        {"licensors", nlohmann::json::array()},
        {"studios", nlohmann::json::array()},
        {"genres", nlohmann::json::array()},
        {"explicit_genres", nlohmann::json::array()},
        {"themes", nlohmann::json::array()},
        {"demographics", nlohmann::json::array()}
    };
    
    jikan::Anime anime = j.get<jikan::Anime>();
    ASSERT_EQ(anime.mal_id, 1);
    ASSERT_EQ(anime.title, "Cowboy Bebop");
    ASSERT(anime.approved);
    ASSERT(!anime.airing);
    ASSERT_EQ(anime.members, 1000000);
    
    return true;
}

// Test Anime parsing with optional fields as null
TEST(JsonParsing_AnimeWithNulls) {
    nlohmann::json j = {
        {"mal_id", 1},
        {"url", "https://myanimelist.net/anime/1"},
        {"title", "Test Anime"},
        {"title_english", nullptr},
        {"title_japanese", nullptr},
        {"type", nullptr},
        {"episodes", nullptr},
        {"score", nullptr},
        {"rank", nullptr},
        {"approved", true},
        {"airing", false},
        {"members", 0},
        {"favorites", 0},
        {"images", {
            {"jpg", {{"image_url", ""}, {"small_image_url", ""}, {"large_image_url", ""}}},
            {"webp", {{"image_url", ""}, {"small_image_url", ""}, {"large_image_url", ""}}}
        }},
        {"titles", nlohmann::json::array()},
        {"title_synonyms", nlohmann::json::array()},
        {"producers", nlohmann::json::array()},
        {"licensors", nlohmann::json::array()},
        {"studios", nlohmann::json::array()},
        {"genres", nlohmann::json::array()},
        {"explicit_genres", nlohmann::json::array()},
        {"themes", nlohmann::json::array()},
        {"demographics", nlohmann::json::array()}
    };
    
    jikan::Anime anime = j.get<jikan::Anime>();
    ASSERT_EQ(anime.mal_id, 1);
    ASSERT(!anime.title_english.has_value());
    ASSERT(!anime.type.has_value());
    ASSERT(!anime.episodes.has_value());
    ASSERT(!anime.score.has_value());
    
    return true;
}

// Test Manga parsing
TEST(JsonParsing_Manga) {
    nlohmann::json j = {
        {"mal_id", 1},
        {"url", "https://myanimelist.net/manga/1"},
        {"title", "Monster"},
        {"approved", true},
        {"publishing", false},
        {"chapters", 162},
        {"volumes", 18},
        {"members", 500000},
        {"favorites", 30000},
        {"images", {
            {"jpg", {{"image_url", ""}, {"small_image_url", ""}, {"large_image_url", ""}}},
            {"webp", {{"image_url", ""}, {"small_image_url", ""}, {"large_image_url", ""}}}
        }},
        {"titles", nlohmann::json::array()},
        {"title_synonyms", nlohmann::json::array()},
        {"authors", nlohmann::json::array()},
        {"serializations", nlohmann::json::array()},
        {"genres", nlohmann::json::array()},
        {"explicit_genres", nlohmann::json::array()},
        {"themes", nlohmann::json::array()},
        {"demographics", nlohmann::json::array()}
    };
    
    jikan::Manga manga = j.get<jikan::Manga>();
    ASSERT_EQ(manga.mal_id, 1);
    ASSERT_EQ(manga.title, "Monster");
    ASSERT(manga.chapters.has_value());
    ASSERT_EQ(manga.chapters.value(), 162);
    
    return true;
}

// Test Character parsing
TEST(JsonParsing_Character) {
    nlohmann::json j = {
        {"mal_id", 1},
        {"url", "https://myanimelist.net/character/1"},
        {"name", "Spike Spiegel"},
        {"nicknames", nlohmann::json::array({"Spike"})},
        {"favorites", 100000},
        {"about", "Main character of Cowboy Bebop"},
        {"images", {
            {"jpg", {{"image_url", ""}, {"small_image_url", ""}, {"large_image_url", ""}}},
            {"webp", {{"image_url", ""}, {"small_image_url", ""}, {"large_image_url", ""}}}
        }}
    };
    
    jikan::Character character = j.get<jikan::Character>();
    ASSERT_EQ(character.mal_id, 1);
    ASSERT_EQ(character.name, "Spike Spiegel");
    ASSERT_EQ(character.favorites, 100000);
    ASSERT(character.about.has_value());
    
    return true;
}

// Test DateRange parsing
TEST(JsonParsing_DateRange) {
    nlohmann::json j = {
        {"from", "1998-04-03T00:00:00+00:00"},
        {"to", "1999-04-24T00:00:00+00:00"},
        {"prop", {
            {"from", {{"day", 3}, {"month", 4}, {"year", 1998}}},
            {"to", {{"day", 24}, {"month", 4}, {"year", 1999}}}
        }},
        {"string", "Apr 3, 1998 to Apr 24, 1999"}
    };
    
    jikan::DateRange dateRange = j.get<jikan::DateRange>();
    ASSERT(dateRange.from.has_value());
    ASSERT(dateRange.to.has_value());
    ASSERT(dateRange.prop_from.year.has_value());
    ASSERT_EQ(dateRange.prop_from.year.value(), 1998);
    
    return true;
}

// Test empty array handling
TEST(JsonParsing_EmptyArrays) {
    nlohmann::json j = {
        {"mal_id", 1},
        {"url", ""},
        {"title", "Test"},
        {"approved", true},
        {"airing", false},
        {"members", 0},
        {"favorites", 0},
        {"images", {
            {"jpg", {{"image_url", ""}, {"small_image_url", ""}, {"large_image_url", ""}}},
            {"webp", {{"image_url", ""}, {"small_image_url", ""}, {"large_image_url", ""}}}
        }},
        {"titles", nlohmann::json::array()},
        {"title_synonyms", nlohmann::json::array()},
        {"producers", nlohmann::json::array()},
        {"licensors", nlohmann::json::array()},
        {"studios", nlohmann::json::array()},
        {"genres", nlohmann::json::array()},
        {"explicit_genres", nlohmann::json::array()},
        {"themes", nlohmann::json::array()},
        {"demographics", nlohmann::json::array()}
    };
    
    jikan::Anime anime = j.get<jikan::Anime>();
    ASSERT(anime.titles.empty());
    ASSERT(anime.genres.empty());
    ASSERT(anime.studios.empty());
    
    return true;
}

// Test Genre parsing
TEST(JsonParsing_Genre) {
    nlohmann::json j = {
        {"mal_id", 1},
        {"name", "Action"},
        {"url", "https://myanimelist.net/anime/genre/1"},
        {"count", 5000}
    };
    
    jikan::Genre genre = j.get<jikan::Genre>();
    ASSERT_EQ(genre.mal_id, 1);
    ASSERT_EQ(genre.name, "Action");
    ASSERT_EQ(genre.count, 5000);
    
    return true;
}
