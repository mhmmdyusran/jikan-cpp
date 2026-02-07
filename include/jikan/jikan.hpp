#ifndef JIKAN_HPP
#define JIKAN_HPP

/**
 * @file jikan.hpp
 * @brief Main header for Jikan C++ Library
 * 
 * Include this single header to use all Jikan API features.
 * 
 * @example
 * ```cpp
 * #include <jikan/jikan.hpp>
 * 
 * int main() {
 *     jikan::Client client;
 *     auto anime = client.anime().getById(1);
 *     std::cout << anime.title << std::endl;
 *     return 0;
 * }
 * ```
 */

// Core
#include "client.hpp"
#include "exceptions.hpp"
#include "rate_limiter.hpp"
#include "http_client.hpp"

// Types
#include "types/common.hpp"
#include "types/anime.hpp"
#include "types/manga.hpp"
#include "types/character.hpp"
#include "types/person.hpp"
#include "types/user.hpp"
#include "types/producer.hpp"
#include "types/magazine.hpp"
#include "types/club.hpp"
#include "types/genre.hpp"
#include "types/review.hpp"
#include "types/recommendation.hpp"
#include "types/schedule.hpp"

// Endpoints
#include "endpoints/anime_endpoint.hpp"
#include "endpoints/manga_endpoint.hpp"
#include "endpoints/characters_endpoint.hpp"
#include "endpoints/people_endpoint.hpp"
#include "endpoints/users_endpoint.hpp"
#include "endpoints/seasons_endpoint.hpp"
#include "endpoints/top_endpoint.hpp"
#include "endpoints/schedule_endpoint.hpp"
#include "endpoints/producers_endpoint.hpp"
#include "endpoints/magazines_endpoint.hpp"
#include "endpoints/clubs_endpoint.hpp"
#include "endpoints/genres_endpoint.hpp"
#include "endpoints/random_endpoint.hpp"
#include "endpoints/reviews_endpoint.hpp"
#include "endpoints/recommendations_endpoint.hpp"
#include "endpoints/watch_endpoint.hpp"

#endif // JIKAN_HPP
