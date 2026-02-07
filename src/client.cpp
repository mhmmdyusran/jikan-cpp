#include "jikan/client.hpp"

namespace jikan {

Client::Client() : Client(ClientConfig{}) {}

Client::Client(const ClientConfig& config) : config_(config) {
    // Create HTTP client
    HttpConfig http_config;
    http_config.base_url = config_.base_url;
    http_config.timeout_seconds = config_.timeout_seconds;
    http_config.user_agent = config_.user_agent;
    http_config.verify_ssl = config_.verify_ssl;
    http_ = std::make_shared<HttpClient>(http_config);
    
    // Create rate limiter
    limiter_ = std::make_shared<RateLimiter>(config_.requests_per_second, config_.max_burst);
    
    // Initialize endpoints
    initEndpoints();
}

Client::~Client() = default;

Client::Client(Client&&) noexcept = default;
Client& Client::operator=(Client&&) noexcept = default;

void Client::initEndpoints() {
    anime_ = std::make_unique<AnimeEndpoint>(http_, limiter_);
    manga_ = std::make_unique<MangaEndpoint>(http_, limiter_);
    characters_ = std::make_unique<CharactersEndpoint>(http_, limiter_);
    people_ = std::make_unique<PeopleEndpoint>(http_, limiter_);
    users_ = std::make_unique<UsersEndpoint>(http_, limiter_);
    seasons_ = std::make_unique<SeasonsEndpoint>(http_, limiter_);
    top_ = std::make_unique<TopEndpoint>(http_, limiter_);
    schedule_ = std::make_unique<ScheduleEndpoint>(http_, limiter_);
    producers_ = std::make_unique<ProducersEndpoint>(http_, limiter_);
    magazines_ = std::make_unique<MagazinesEndpoint>(http_, limiter_);
    clubs_ = std::make_unique<ClubsEndpoint>(http_, limiter_);
    genres_ = std::make_unique<GenresEndpoint>(http_, limiter_);
    random_ = std::make_unique<RandomEndpoint>(http_, limiter_);
    reviews_ = std::make_unique<ReviewsEndpoint>(http_, limiter_);
    recommendations_ = std::make_unique<RecommendationsEndpoint>(http_, limiter_);
    watch_ = std::make_unique<WatchEndpoint>(http_, limiter_);
}

AnimeEndpoint& Client::anime() { return *anime_; }
MangaEndpoint& Client::manga() { return *manga_; }
CharactersEndpoint& Client::characters() { return *characters_; }
PeopleEndpoint& Client::people() { return *people_; }
UsersEndpoint& Client::users() { return *users_; }
SeasonsEndpoint& Client::seasons() { return *seasons_; }
TopEndpoint& Client::top() { return *top_; }
ScheduleEndpoint& Client::schedule() { return *schedule_; }
ProducersEndpoint& Client::producers() { return *producers_; }
MagazinesEndpoint& Client::magazines() { return *magazines_; }
ClubsEndpoint& Client::clubs() { return *clubs_; }
GenresEndpoint& Client::genres() { return *genres_; }
RandomEndpoint& Client::random() { return *random_; }
ReviewsEndpoint& Client::reviews() { return *reviews_; }
RecommendationsEndpoint& Client::recommendations() { return *recommendations_; }
WatchEndpoint& Client::watch() { return *watch_; }

} // namespace jikan
