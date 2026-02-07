/**
 * @file test_endpoints.cpp
 * @brief Unit tests for all Jikan API endpoint classes
 * 
 * These tests verify the endpoint classes are properly structured
 * and can be instantiated. Live API tests require network access.
 * 
 * NOTE: This file is included by test_main.cpp which defines the test macros.
 */

#include <iostream>
#include <string>
#include <cassert>
#include <memory>

// Include all endpoint headers
#include "jikan/endpoints/anime_endpoint.hpp"
#include "jikan/endpoints/manga_endpoint.hpp"
#include "jikan/endpoints/characters_endpoint.hpp"
#include "jikan/endpoints/people_endpoint.hpp"
#include "jikan/endpoints/users_endpoint.hpp"
#include "jikan/endpoints/seasons_endpoint.hpp"
#include "jikan/endpoints/top_endpoint.hpp"
#include "jikan/endpoints/schedule_endpoint.hpp"
#include "jikan/endpoints/producers_endpoint.hpp"
#include "jikan/endpoints/magazines_endpoint.hpp"
#include "jikan/endpoints/clubs_endpoint.hpp"
#include "jikan/endpoints/genres_endpoint.hpp"
#include "jikan/endpoints/random_endpoint.hpp"
#include "jikan/endpoints/reviews_endpoint.hpp"
#include "jikan/endpoints/recommendations_endpoint.hpp"
#include "jikan/endpoints/watch_endpoint.hpp"
#include "jikan/http_client.hpp"
#include "jikan/rate_limiter.hpp"

// Endpoint test counters (separate from main test counters)
static int ep_passed = 0;
static int ep_failed = 0;

// Endpoint-specific test macros
#define EP_TEST(name) static void ep_test_##name()
#define EP_RUN_TEST(name) do { \
    std::cout << "Running " #name "... "; \
    try { \
        ep_test_##name(); \
        std::cout << "PASSED" << std::endl; \
        ep_passed++; \
    } catch (const std::exception& e) { \
        std::cout << "FAILED: " << e.what() << std::endl; \
        ep_failed++; \
    } \
} while(0)

#define EP_ASSERT_TRUE(x) if (!(x)) throw std::runtime_error("Assertion failed: " #x)
#define EP_ASSERT_FALSE(x) if (x) throw std::runtime_error("Assertion failed: !" #x)
#define EP_ASSERT_EQ(a, b) if ((a) != (b)) throw std::runtime_error("Assertion failed: " #a " == " #b)

// =============================================================================
// Anime Endpoint Tests
// =============================================================================

EP_TEST(anime_search_params_default) {
    jikan::AnimeSearchParams params;
    auto query = params.toQueryParams();
    EP_ASSERT_TRUE(query.empty());
}

EP_TEST(anime_search_params_with_values) {
    jikan::AnimeSearchParams params;
    params.q = "Naruto";
    params.type = "tv";
    params.status = "complete";
    params.min_score = 7.0;
    params.page = 1;
    params.limit = 25;
    params.sfw = true;
    
    auto query = params.toQueryParams();
    EP_ASSERT_EQ(query["q"], "Naruto");
    EP_ASSERT_EQ(query["type"], "tv");
    EP_ASSERT_EQ(query["status"], "complete");
    EP_ASSERT_EQ(query["page"], "1");
    EP_ASSERT_EQ(query["limit"], "25");
    EP_ASSERT_EQ(query["sfw"], "true");
}

EP_TEST(anime_search_params_order_sort) {
    jikan::AnimeSearchParams params;
    params.order_by = "score";
    params.sort = "desc";
    
    auto query = params.toQueryParams();
    EP_ASSERT_EQ(query["order_by"], "score");
    EP_ASSERT_EQ(query["sort"], "desc");
}

EP_TEST(anime_search_params_genres) {
    jikan::AnimeSearchParams params;
    params.genres = "1,2,3";
    params.genres_exclude = "4,5";
    
    auto query = params.toQueryParams();
    EP_ASSERT_EQ(query["genres"], "1,2,3");
    EP_ASSERT_EQ(query["genres_exclude"], "4,5");
}

// =============================================================================
// Manga Endpoint Tests
// =============================================================================

EP_TEST(manga_search_params_default) {
    jikan::MangaSearchParams params;
    auto query = params.toQueryParams();
    EP_ASSERT_TRUE(query.empty());
}

EP_TEST(manga_search_params_with_values) {
    jikan::MangaSearchParams params;
    params.q = "One Piece";
    params.type = "manga";
    params.status = "publishing";
    params.min_score = 8.0;
    
    auto query = params.toQueryParams();
    EP_ASSERT_EQ(query["q"], "One Piece");
    EP_ASSERT_EQ(query["type"], "manga");
    EP_ASSERT_EQ(query["status"], "publishing");
}

EP_TEST(manga_search_params_magazines) {
    jikan::MangaSearchParams params;
    params.magazines = "1,2";
    
    auto query = params.toQueryParams();
    EP_ASSERT_EQ(query["magazines"], "1,2");
}

// =============================================================================
// Character Endpoint Tests
// =============================================================================

EP_TEST(character_search_params_default) {
    jikan::CharacterSearchParams params;
    auto query = params.toQueryParams();
    EP_ASSERT_TRUE(query.empty());
}

EP_TEST(character_search_params_with_values) {
    jikan::CharacterSearchParams params;
    params.q = "Luffy";
    params.page = 1;
    params.limit = 10;
    params.order_by = "favorites";
    
    auto query = params.toQueryParams();
    EP_ASSERT_EQ(query["q"], "Luffy");
    EP_ASSERT_EQ(query["page"], "1");
    EP_ASSERT_EQ(query["limit"], "10");
    EP_ASSERT_EQ(query["order_by"], "favorites");
}

// =============================================================================
// People Endpoint Tests
// =============================================================================

EP_TEST(people_search_params_default) {
    jikan::PeopleSearchParams params;
    auto query = params.toQueryParams();
    EP_ASSERT_TRUE(query.empty());
}

EP_TEST(people_search_params_with_values) {
    jikan::PeopleSearchParams params;
    params.q = "Hayao Miyazaki";
    params.page = 1;
    
    auto query = params.toQueryParams();
    EP_ASSERT_EQ(query["q"], "Hayao Miyazaki");
    EP_ASSERT_EQ(query["page"], "1");
}

// =============================================================================
// User Endpoint Tests
// =============================================================================

EP_TEST(user_search_params_default) {
    jikan::UserSearchParams params;
    auto query = params.toQueryParams();
    EP_ASSERT_TRUE(query.empty());
}

EP_TEST(user_search_params_with_values) {
    jikan::UserSearchParams params;
    params.q = "test";
    params.gender = "male";
    params.min_age = 18;
    params.max_age = 30;
    
    auto query = params.toQueryParams();
    EP_ASSERT_EQ(query["q"], "test");
    EP_ASSERT_EQ(query["gender"], "male");
    EP_ASSERT_EQ(query["min_age"], "18");
    EP_ASSERT_EQ(query["max_age"], "30");
}

EP_TEST(user_list_params) {
    jikan::UserListParams params;
    params.status = "completed";
    
    auto query = params.toQueryParams();
    EP_ASSERT_EQ(query["status"], "completed");
}

// =============================================================================
// Seasons Endpoint Tests
// =============================================================================

EP_TEST(season_params_default) {
    jikan::SeasonParams params;
    auto query = params.toQueryParams();
    EP_ASSERT_TRUE(query.empty());
}

EP_TEST(season_params_with_values) {
    jikan::SeasonParams params;
    params.filter = "tv";
    params.sfw = true;
    params.page = 2;
    
    auto query = params.toQueryParams();
    EP_ASSERT_EQ(query["filter"], "tv");
    EP_ASSERT_EQ(query["sfw"], "true");
    EP_ASSERT_EQ(query["page"], "2");
}

// =============================================================================
// Top Endpoint Tests
// =============================================================================

EP_TEST(top_anime_params_default) {
    jikan::TopAnimeParams params;
    auto query = params.toQueryParams();
    EP_ASSERT_TRUE(query.empty());
}

EP_TEST(top_anime_params_with_values) {
    jikan::TopAnimeParams params;
    params.type = "tv";
    params.filter = "airing";
    params.page = 1;
    params.limit = 25;
    
    auto query = params.toQueryParams();
    EP_ASSERT_EQ(query["type"], "tv");
    EP_ASSERT_EQ(query["filter"], "airing");
    EP_ASSERT_EQ(query["page"], "1");
}

EP_TEST(top_manga_params_with_values) {
    jikan::TopMangaParams params;
    params.type = "manga";
    params.filter = "publishing";
    
    auto query = params.toQueryParams();
    EP_ASSERT_EQ(query["type"], "manga");
    EP_ASSERT_EQ(query["filter"], "publishing");
}

// =============================================================================
// Schedule Endpoint Tests
// =============================================================================

EP_TEST(schedule_params_default) {
    jikan::ScheduleParams params;
    auto query = params.toQueryParams();
    EP_ASSERT_TRUE(query.empty());
}

EP_TEST(schedule_params_with_values) {
    jikan::ScheduleParams params;
    params.filter = "monday";
    params.sfw = true;
    params.page = 1;
    
    auto query = params.toQueryParams();
    EP_ASSERT_EQ(query["filter"], "monday");
    EP_ASSERT_EQ(query["sfw"], "true");
}

// =============================================================================
// Producer Endpoint Tests
// =============================================================================

EP_TEST(producer_search_params_default) {
    jikan::ProducerSearchParams params;
    auto query = params.toQueryParams();
    EP_ASSERT_TRUE(query.empty());
}

EP_TEST(producer_search_params_with_values) {
    jikan::ProducerSearchParams params;
    params.q = "MAPPA";
    params.page = 1;
    params.order_by = "count";
    
    auto query = params.toQueryParams();
    EP_ASSERT_EQ(query["q"], "MAPPA");
    EP_ASSERT_EQ(query["page"], "1");
    EP_ASSERT_EQ(query["order_by"], "count");
}

// =============================================================================
// Magazine Endpoint Tests
// =============================================================================

EP_TEST(magazine_search_params_default) {
    jikan::MagazineSearchParams params;
    auto query = params.toQueryParams();
    EP_ASSERT_TRUE(query.empty());
}

EP_TEST(magazine_search_params_with_values) {
    jikan::MagazineSearchParams params;
    params.q = "Shounen Jump";
    params.page = 1;
    
    auto query = params.toQueryParams();
    EP_ASSERT_EQ(query["q"], "Shounen Jump");
    EP_ASSERT_EQ(query["page"], "1");
}

// =============================================================================
// Club Endpoint Tests
// =============================================================================

EP_TEST(club_search_params_default) {
    jikan::ClubSearchParams params;
    auto query = params.toQueryParams();
    EP_ASSERT_TRUE(query.empty());
}

EP_TEST(club_search_params_with_values) {
    jikan::ClubSearchParams params;
    params.q = "anime";
    params.type = "public";
    params.category = "anime";
    
    auto query = params.toQueryParams();
    EP_ASSERT_EQ(query["q"], "anime");
    EP_ASSERT_EQ(query["type"], "public");
    EP_ASSERT_EQ(query["category"], "anime");
}

// =============================================================================
// Genre Endpoint Tests
// =============================================================================

EP_TEST(genre_params_default) {
    jikan::GenreParams params;
    auto query = params.toQueryParams();
    EP_ASSERT_TRUE(query.empty());
}

EP_TEST(genre_params_with_values) {
    jikan::GenreParams params;
    params.filter = "genres";
    
    auto query = params.toQueryParams();
    EP_ASSERT_EQ(query["filter"], "genres");
}

// =============================================================================
// Reviews Endpoint Tests
// =============================================================================

EP_TEST(reviews_params_default) {
    jikan::ReviewParams params;
    auto query = params.toQueryParams();
    EP_ASSERT_TRUE(query.empty());
}

EP_TEST(reviews_params_with_values) {
    jikan::ReviewParams params;
    params.page = 2;
    params.preliminary = true;
    params.spoilers = false;
    
    auto query = params.toQueryParams();
    EP_ASSERT_EQ(query["page"], "2");
    EP_ASSERT_EQ(query["preliminary"], "true");
    EP_ASSERT_EQ(query["spoilers"], "false");
}

// =============================================================================
// Recommendations Endpoint Tests
// =============================================================================

EP_TEST(recommendations_params_default) {
    jikan::RecommendationParams params;
    auto query = params.toQueryParams();
    EP_ASSERT_TRUE(query.empty());
}

EP_TEST(recommendations_params_with_values) {
    jikan::RecommendationParams params;
    params.page = 3;
    
    auto query = params.toQueryParams();
    EP_ASSERT_EQ(query["page"], "3");
}

// =============================================================================
// Watch Endpoint Tests
// =============================================================================

EP_TEST(watch_params_default) {
    jikan::WatchParams params;
    auto query = params.toQueryParams();
    EP_ASSERT_TRUE(query.empty());
}

EP_TEST(watch_params_with_values) {
    jikan::WatchParams params;
    params.page = 1;
    
    auto query = params.toQueryParams();
    EP_ASSERT_EQ(query["page"], "1");
}

// =============================================================================
// Endpoint Class Instantiation Tests
// =============================================================================

EP_TEST(endpoint_instantiation) {
    // Create HTTP config
    jikan::HttpConfig config;
    config.base_url = "https://api.jikan.moe/v4";
    
    // Create HTTP client and rate limiter
    auto http = std::make_shared<jikan::HttpClient>(config);
    auto limiter = std::make_shared<jikan::RateLimiter>(3.0, 3.0);
    
    // Verify all endpoints can be instantiated
    jikan::AnimeEndpoint anime(http, limiter);
    jikan::MangaEndpoint manga(http, limiter);
    jikan::CharactersEndpoint characters(http, limiter);
    jikan::PeopleEndpoint people(http, limiter);
    jikan::UsersEndpoint users(http, limiter);
    jikan::SeasonsEndpoint seasons(http, limiter);
    jikan::TopEndpoint top(http, limiter);
    jikan::ScheduleEndpoint schedule(http, limiter);
    jikan::ProducersEndpoint producers(http, limiter);
    jikan::MagazinesEndpoint magazines(http, limiter);
    jikan::ClubsEndpoint clubs(http, limiter);
    jikan::GenresEndpoint genres(http, limiter);
    jikan::RandomEndpoint random(http, limiter);
    jikan::ReviewsEndpoint reviews(http, limiter);
    jikan::RecommendationsEndpoint recommendations(http, limiter);
    jikan::WatchEndpoint watch(http, limiter);
    
    // If we get here, all endpoints were instantiated successfully
    EP_ASSERT_TRUE(true);
}

// =============================================================================
// Main Test Runner
// =============================================================================

int run_endpoint_tests() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "Running Endpoint Tests" << std::endl;
    std::cout << "========================================\n" << std::endl;
    
    // Anime tests
    EP_RUN_TEST(anime_search_params_default);
    EP_RUN_TEST(anime_search_params_with_values);
    EP_RUN_TEST(anime_search_params_order_sort);
    EP_RUN_TEST(anime_search_params_genres);
    
    // Manga tests
    EP_RUN_TEST(manga_search_params_default);
    EP_RUN_TEST(manga_search_params_with_values);
    EP_RUN_TEST(manga_search_params_magazines);
    
    // Character tests
    EP_RUN_TEST(character_search_params_default);
    EP_RUN_TEST(character_search_params_with_values);
    
    // People tests
    EP_RUN_TEST(people_search_params_default);
    EP_RUN_TEST(people_search_params_with_values);
    
    // User tests
    EP_RUN_TEST(user_search_params_default);
    EP_RUN_TEST(user_search_params_with_values);
    EP_RUN_TEST(user_list_params);
    
    // Season tests
    EP_RUN_TEST(season_params_default);
    EP_RUN_TEST(season_params_with_values);
    
    // Top tests
    EP_RUN_TEST(top_anime_params_default);
    EP_RUN_TEST(top_anime_params_with_values);
    EP_RUN_TEST(top_manga_params_with_values);
    
    // Schedule tests
    EP_RUN_TEST(schedule_params_default);
    EP_RUN_TEST(schedule_params_with_values);
    
    // Producer tests
    EP_RUN_TEST(producer_search_params_default);
    EP_RUN_TEST(producer_search_params_with_values);
    
    // Magazine tests
    EP_RUN_TEST(magazine_search_params_default);
    EP_RUN_TEST(magazine_search_params_with_values);
    
    // Club tests
    EP_RUN_TEST(club_search_params_default);
    EP_RUN_TEST(club_search_params_with_values);
    
    // Genre tests
    EP_RUN_TEST(genre_params_default);
    EP_RUN_TEST(genre_params_with_values);
    
    // Reviews tests
    EP_RUN_TEST(reviews_params_default);
    EP_RUN_TEST(reviews_params_with_values);
    
    // Recommendations tests
    EP_RUN_TEST(recommendations_params_default);
    EP_RUN_TEST(recommendations_params_with_values);
    
    // Watch tests
    EP_RUN_TEST(watch_params_default);
    EP_RUN_TEST(watch_params_with_values);
    
    // Endpoint instantiation test
    EP_RUN_TEST(endpoint_instantiation);
    
    std::cout << "\n========================================" << std::endl;
    std::cout << "Endpoint Tests Complete" << std::endl;
    std::cout << "Passed: " << ep_passed << " | Failed: " << ep_failed << std::endl;
    std::cout << "========================================\n" << std::endl;
    
    return ep_failed;
}
