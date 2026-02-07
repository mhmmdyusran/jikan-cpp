#ifndef JIKAN_CLIENT_HPP
#define JIKAN_CLIENT_HPP

#include "http_client.hpp"
#include "rate_limiter.hpp"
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
#include <memory>
#include <string>

namespace jikan {

/**
 * @brief Client configuration
 */
struct ClientConfig {
    std::string base_url = "https://api.jikan.moe/v4";
    int timeout_seconds = 30;
    double requests_per_second = 3.0;  // Rate limit
    double max_burst = 3.0;            // Max burst requests
    std::string user_agent = "jikan-cpp/1.0";
    bool verify_ssl = true;
};

/**
 * @brief Main Jikan API client
 * 
 * This is the main entry point for interacting with the Jikan API.
 * All requests are automatically rate-limited to comply with API limits.
 * 
 * @example
 * ```cpp
 * jikan::Client client;
 * auto anime = client.anime().getById(1);
 * std::cout << anime.title << std::endl;
 * ```
 */
class Client {
public:
    /**
     * @brief Construct client with default configuration
     */
    Client();
    
    /**
     * @brief Construct client with custom configuration
     */
    explicit Client(const ClientConfig& config);
    
    ~Client();
    
    // Disable copy
    Client(const Client&) = delete;
    Client& operator=(const Client&) = delete;
    
    // Enable move
    Client(Client&&) noexcept;
    Client& operator=(Client&&) noexcept;
    
    // Endpoint accessors
    AnimeEndpoint& anime();
    MangaEndpoint& manga();
    CharactersEndpoint& characters();
    PeopleEndpoint& people();
    UsersEndpoint& users();
    SeasonsEndpoint& seasons();
    TopEndpoint& top();
    ScheduleEndpoint& schedule();
    ProducersEndpoint& producers();
    MagazinesEndpoint& magazines();
    ClubsEndpoint& clubs();
    GenresEndpoint& genres();
    RandomEndpoint& random();
    ReviewsEndpoint& reviews();
    RecommendationsEndpoint& recommendations();
    WatchEndpoint& watch();
    
    /**
     * @brief Get current configuration
     */
    const ClientConfig& getConfig() const { return config_; }
    
    /**
     * @brief Get rate limiter for manual control
     */
    std::shared_ptr<RateLimiter> getRateLimiter() const { return limiter_; }

private:
    void initEndpoints();
    
    ClientConfig config_;
    std::shared_ptr<HttpClient> http_;
    std::shared_ptr<RateLimiter> limiter_;
    
    std::unique_ptr<AnimeEndpoint> anime_;
    std::unique_ptr<MangaEndpoint> manga_;
    std::unique_ptr<CharactersEndpoint> characters_;
    std::unique_ptr<PeopleEndpoint> people_;
    std::unique_ptr<UsersEndpoint> users_;
    std::unique_ptr<SeasonsEndpoint> seasons_;
    std::unique_ptr<TopEndpoint> top_;
    std::unique_ptr<ScheduleEndpoint> schedule_;
    std::unique_ptr<ProducersEndpoint> producers_;
    std::unique_ptr<MagazinesEndpoint> magazines_;
    std::unique_ptr<ClubsEndpoint> clubs_;
    std::unique_ptr<GenresEndpoint> genres_;
    std::unique_ptr<RandomEndpoint> random_;
    std::unique_ptr<ReviewsEndpoint> reviews_;
    std::unique_ptr<RecommendationsEndpoint> recommendations_;
    std::unique_ptr<WatchEndpoint> watch_;
};

} // namespace jikan

#endif // JIKAN_CLIENT_HPP
