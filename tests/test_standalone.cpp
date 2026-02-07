/**
 * @file test_standalone.cpp  
 * @brief Standalone unit tests that don't require libcurl
 * 
 * These tests can run without building the full library.
 * Compile with: g++ -std=c++17 -I./include -I./third_party tests/test_standalone.cpp -o tests/run_tests
 */

#include <iostream>
#include <string>
#include <cassert>
#include <memory>
#include <chrono>
#include <thread>
#include <cmath>

// Include types (header-only, no curl needed)
#include "jikan/types/common.hpp"
#include "jikan/types/anime.hpp"
#include "jikan/types/manga.hpp"
#include "jikan/types/character.hpp"
#include "jikan/types/user.hpp"
#include "jikan/rate_limiter.hpp"
#include "jikan/exceptions.hpp"

// Simple test framework macros
#define TEST(name) void test_##name()
#define RUN_TEST(name) do { \
    std::cout << "Running " #name "... "; \
    try { \
        test_##name(); \
        std::cout << "PASSED" << std::endl; \
        passed++; \
    } catch (const std::exception& e) { \
        std::cout << "FAILED: " << e.what() << std::endl; \
        failed++; \
    } \
} while(0)

#define ASSERT_TRUE(x) if (!(x)) throw std::runtime_error("Assertion failed: " #x)
#define ASSERT_FALSE(x) if (x) throw std::runtime_error("Assertion failed: !" #x)
#define ASSERT_EQ(a, b) if ((a) != (b)) throw std::runtime_error("Assertion failed: " #a " == " #b)
#define ASSERT_NEAR(a, b, eps) if (std::abs((a) - (b)) > (eps)) throw std::runtime_error("Assertion failed: " #a " ~= " #b)

static int passed = 0;
static int failed = 0;

// =============================================================================
// Rate Limiter Tests
// =============================================================================

TEST(rate_limiter_creation) {
    jikan::RateLimiter limiter(3.0, 3.0);
    ASSERT_TRUE(true);
}

TEST(rate_limiter_acquire) {
    jikan::RateLimiter limiter(5.0, 5.0);
    
    // Should be able to acquire 5 tokens immediately
    for (int i = 0; i < 5; i++) {
        limiter.acquire();
    }
    ASSERT_TRUE(true);
}

TEST(rate_limiter_try_acquire) {
    jikan::RateLimiter limiter(2.0, 2.0);
    
    ASSERT_TRUE(limiter.tryAcquire());
    ASSERT_TRUE(limiter.tryAcquire());
    // Third should fail
    ASSERT_FALSE(limiter.tryAcquire());
}

TEST(rate_limiter_reset) {
    jikan::RateLimiter limiter(2.0, 2.0);
    
    limiter.tryAcquire();
    limiter.tryAcquire();
    ASSERT_FALSE(limiter.tryAcquire());
    
    limiter.reset();
    ASSERT_TRUE(limiter.tryAcquire());
}

// =============================================================================
// Exception Tests  
// =============================================================================

TEST(not_found_exception) {
    jikan::NotFoundException ex("Anime not found");
    ASSERT_TRUE(std::string(ex.what()).find("not found") != std::string::npos);
}

TEST(rate_limit_exception) {
    jikan::RateLimitException ex("Rate limit exceeded");
    ASSERT_TRUE(std::string(ex.what()).find("limit") != std::string::npos);
}

TEST(api_exception_with_status) {
    jikan::ApiException ex(400, "Bad request");
    ASSERT_EQ(ex.getStatusCode(), 400);
}

TEST(network_exception) {
    jikan::NetworkException ex("Connection failed");
    ASSERT_TRUE(std::string(ex.what()).find("failed") != std::string::npos);
}

TEST(parse_exception) {
    jikan::ParseException ex("Invalid JSON");
    ASSERT_TRUE(std::string(ex.what()).find("JSON") != std::string::npos);
}

// =============================================================================
// JSON Parsing Tests (Types)
// =============================================================================

TEST(parse_image_urls) {
    jikan::json j = {
        {"image_url", "https://example.com/image.jpg"},
        {"small_image_url", "https://example.com/small.jpg"},
        {"large_image_url", "https://example.com/large.jpg"}
    };
    
    auto urls = j.get<jikan::ImageUrls>();
    ASSERT_EQ(urls.image_url, "https://example.com/image.jpg");
}

TEST(parse_mal_url) {
    jikan::json j = {
        {"mal_id", 1},
        {"type", "anime"},
        {"name", "Action"},
        {"url", "https://myanimelist.net/anime/genre/1/Action"}
    };
    
    auto url = j.get<jikan::MalUrl>();
    ASSERT_EQ(url.mal_id, 1);
    ASSERT_EQ(url.name, "Action");
}

TEST(parse_title) {
    jikan::json j = {
        {"type", "Default"},
        {"title", "Cowboy Bebop"}
    };
    
    auto title = j.get<jikan::Title>();
    ASSERT_EQ(title.type, "Default");
    ASSERT_EQ(title.title, "Cowboy Bebop");
}

TEST(parse_anime_basic) {
    jikan::json j = {
        {"mal_id", 1},
        {"url", "https://myanimelist.net/anime/1"},
        {"title", "Cowboy Bebop"},
        {"score", 8.75},
        {"episodes", 26},
        {"status", "Finished Airing"},
        {"synopsis", "A great anime"},
        {"images", {
            {"jpg", {
                {"image_url", "https://example.com/1.jpg"},
                {"small_image_url", ""},
                {"large_image_url", ""}
            }},
            {"webp", {
                {"image_url", ""},
                {"small_image_url", ""},
                {"large_image_url", ""}
            }}
        }}
    };
    
    auto anime = j.get<jikan::Anime>();
    ASSERT_EQ(anime.mal_id, 1);
    ASSERT_EQ(anime.title, "Cowboy Bebop");
    ASSERT_TRUE(anime.score.has_value());
    ASSERT_NEAR(*anime.score, 8.75, 0.01);
    ASSERT_EQ(*anime.episodes, 26);
}

TEST(parse_manga_basic) {
    jikan::json j = {
        {"mal_id", 1},
        {"url", "https://myanimelist.net/manga/1"},
        {"title", "Monster"},
        {"score", 9.1},
        {"chapters", 162},
        {"volumes", 18},
        {"status", "Finished"},
        {"images", {
            {"jpg", {
                {"image_url", "https://example.com/1.jpg"},
                {"small_image_url", ""},
                {"large_image_url", ""}
            }},
            {"webp", {
                {"image_url", ""},
                {"small_image_url", ""},
                {"large_image_url", ""}
            }}
        }}
    };
    
    auto manga = j.get<jikan::Manga>();
    ASSERT_EQ(manga.mal_id, 1);
    ASSERT_EQ(manga.title, "Monster");
    ASSERT_EQ(*manga.chapters, 162);
}

TEST(parse_pagination) {
    jikan::json j = {
        {"last_visible_page", 10},
        {"has_next_page", true},
        {"current_page", 1},
        {"items", {
            {"count", 25},
            {"total", 250},
            {"per_page", 25}
        }}
    };
    
    auto page = j.get<jikan::Pagination>();
    ASSERT_EQ(page.last_visible_page, 10);
    ASSERT_TRUE(page.has_next_page);
    ASSERT_EQ(page.items.total, 250);
}

TEST(parse_character_basic) {
    jikan::json j = {
        {"mal_id", 1},
        {"url", "https://myanimelist.net/character/1"},
        {"name", "Spike Spiegel"},
        {"favorites", 100000},
        {"images", {
            {"jpg", {
                {"image_url", "https://example.com/1.jpg"},
                {"small_image_url", ""},
                {"large_image_url", ""}
            }},
            {"webp", {
                {"image_url", ""},
                {"small_image_url", ""},
                {"large_image_url", ""}
            }}
        }}
    };
    
    auto character = j.get<jikan::Character>();
    ASSERT_EQ(character.mal_id, 1);
    ASSERT_EQ(character.name, "Spike Spiegel");
}

// =============================================================================
// User Types Tests
// =============================================================================

TEST(user_statistics_defaults) {
    jikan::UserStatistics stats;
    ASSERT_NEAR(stats.anime.mean_score, 0.0, 0.01);
    ASSERT_EQ(stats.anime.completed, 0);
}

TEST(user_favorites_defaults) {
    jikan::UserFavorites favs;
    ASSERT_TRUE(favs.anime.empty());
    ASSERT_TRUE(favs.manga.empty());
}

// =============================================================================
// Date Parsing Tests
// =============================================================================

TEST(parse_date_range) {
    jikan::json j = {
        {"from", "1998-04-03T00:00:00+00:00"},
        {"to", "1999-04-24T00:00:00+00:00"},
        {"prop", {
            {"from", {{"day", 3}, {"month", 4}, {"year", 1998}}},
            {"to", {{"day", 24}, {"month", 4}, {"year", 1999}}}
        }},
        {"string", "Apr 3, 1998 to Apr 24, 1999"}
    };
    
    auto range = j.get<jikan::DateRange>();
    ASSERT_TRUE(range.from.has_value());
    ASSERT_EQ(*range.prop_from.year, 1998);
}

// =============================================================================
// Main
// =============================================================================

int main() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "  Jikan C++ Library - Standalone Tests  " << std::endl;
    std::cout << "========================================\n" << std::endl;
    
    // Rate Limiter Tests
    std::cout << "\n--- Rate Limiter Tests ---\n" << std::endl;
    RUN_TEST(rate_limiter_creation);
    RUN_TEST(rate_limiter_acquire);
    RUN_TEST(rate_limiter_try_acquire);
    RUN_TEST(rate_limiter_reset);
    
    // Exception Tests
    std::cout << "\n--- Exception Tests ---\n" << std::endl;
    RUN_TEST(not_found_exception);
    RUN_TEST(rate_limit_exception);
    RUN_TEST(api_exception_with_status);
    RUN_TEST(network_exception);
    RUN_TEST(parse_exception);
    
    // JSON Parsing Tests
    std::cout << "\n--- JSON Parsing Tests ---\n" << std::endl;
    RUN_TEST(parse_image_urls);
    RUN_TEST(parse_mal_url);
    RUN_TEST(parse_title);
    RUN_TEST(parse_anime_basic);
    RUN_TEST(parse_manga_basic);
    RUN_TEST(parse_pagination);
    RUN_TEST(parse_character_basic);
    
    // User Types Tests
    std::cout << "\n--- User Types Tests ---\n" << std::endl;
    RUN_TEST(user_statistics_defaults);
    RUN_TEST(user_favorites_defaults);
    
    // Date Parsing Tests
    std::cout << "\n--- Date Parsing Tests ---\n" << std::endl;
    RUN_TEST(parse_date_range);
    
    std::cout << "\n========================================" << std::endl;
    std::cout << "Results: " << passed << " passed, " << failed << " failed" << std::endl;
    std::cout << "========================================\n" << std::endl;
    
    return failed > 0 ? 1 : 0;
}
