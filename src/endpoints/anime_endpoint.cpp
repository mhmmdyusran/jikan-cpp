#include "jikan/endpoints/anime_endpoint.hpp"
#include "jikan/exceptions.hpp"

namespace jikan {

AnimeEndpoint::AnimeEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter)
    : http_(std::move(http)), limiter_(std::move(limiter)) {}

json AnimeEndpoint::fetchJson(const std::string& endpoint, const QueryParams& params) {
    limiter_->acquire();
    
    auto response = http_->get(endpoint, params);
    
    if (response.isNotFound()) {
        throw NotFoundException("Anime resource not found");
    }
    if (response.isRateLimited()) {
        throw RateLimitException();
    }
    if (!response.isSuccess()) {
        throw ApiException(response.status_code, response.body);
    }
    
    try {
        return json::parse(response.body);
    } catch (const json::parse_error& e) {
        throw ParseException(e.what());
    }
}

Anime AnimeEndpoint::getById(int id) {
    auto j = fetchJson("/anime/" + std::to_string(id));
    return j["data"].get<Anime>();
}

Anime AnimeEndpoint::getFullById(int id) {
    auto j = fetchJson("/anime/" + std::to_string(id) + "/full");
    return j["data"].get<Anime>();
}

std::vector<AnimeCharacter> AnimeEndpoint::getCharacters(int id) {
    auto j = fetchJson("/anime/" + std::to_string(id) + "/characters");
    return j["data"].get<std::vector<AnimeCharacter>>();
}

std::vector<AnimeStaff> AnimeEndpoint::getStaff(int id) {
    auto j = fetchJson("/anime/" + std::to_string(id) + "/staff");
    return j["data"].get<std::vector<AnimeStaff>>();
}

ApiResponse<std::vector<AnimeEpisode>> AnimeEndpoint::getEpisodes(int id, int page) {
    QueryParams params;
    params["page"] = std::to_string(page);
    auto j = fetchJson("/anime/" + std::to_string(id) + "/episodes", params);
    return j.get<ApiResponse<std::vector<AnimeEpisode>>>();
}

AnimeEpisode AnimeEndpoint::getEpisode(int id, int episode) {
    auto j = fetchJson("/anime/" + std::to_string(id) + "/episodes/" + std::to_string(episode));
    return j["data"].get<AnimeEpisode>();
}

ApiResponse<std::vector<AnimeNews>> AnimeEndpoint::getNews(int id, int page) {
    QueryParams params;
    params["page"] = std::to_string(page);
    auto j = fetchJson("/anime/" + std::to_string(id) + "/news", params);
    return j.get<ApiResponse<std::vector<AnimeNews>>>();
}

std::vector<ForumTopic> AnimeEndpoint::getForum(int id, const std::string& filter) {
    QueryParams params;
    if (!filter.empty()) params["filter"] = filter;
    auto j = fetchJson("/anime/" + std::to_string(id) + "/forum", params);
    return j["data"].get<std::vector<ForumTopic>>();
}

AnimeVideos AnimeEndpoint::getVideos(int id) {
    auto j = fetchJson("/anime/" + std::to_string(id) + "/videos");
    return j["data"].get<AnimeVideos>();
}

ApiResponse<std::vector<VideoEpisode>> AnimeEndpoint::getVideosEpisodes(int id, int page) {
    QueryParams params;
    params["page"] = std::to_string(page);
    auto j = fetchJson("/anime/" + std::to_string(id) + "/videos/episodes", params);
    return j.get<ApiResponse<std::vector<VideoEpisode>>>();
}

std::vector<Picture> AnimeEndpoint::getPictures(int id) {
    auto j = fetchJson("/anime/" + std::to_string(id) + "/pictures");
    return j["data"].get<std::vector<Picture>>();
}

AnimeStatistics AnimeEndpoint::getStatistics(int id) {
    auto j = fetchJson("/anime/" + std::to_string(id) + "/statistics");
    return j["data"].get<AnimeStatistics>();
}

MoreInfo AnimeEndpoint::getMoreInfo(int id) {
    auto j = fetchJson("/anime/" + std::to_string(id) + "/moreinfo");
    return j["data"].get<MoreInfo>();
}

std::vector<AnimeRecommendation> AnimeEndpoint::getRecommendations(int id) {
    auto j = fetchJson("/anime/" + std::to_string(id) + "/recommendations");
    return j["data"].get<std::vector<AnimeRecommendation>>();
}

ApiResponse<std::vector<AnimeUserUpdate>> AnimeEndpoint::getUserUpdates(int id, int page) {
    QueryParams params;
    params["page"] = std::to_string(page);
    auto j = fetchJson("/anime/" + std::to_string(id) + "/userupdates", params);
    return j.get<ApiResponse<std::vector<AnimeUserUpdate>>>();
}

ApiResponse<std::vector<AnimeReview>> AnimeEndpoint::getReviews(int id, int page) {
    QueryParams params;
    params["page"] = std::to_string(page);
    auto j = fetchJson("/anime/" + std::to_string(id) + "/reviews", params);
    return j.get<ApiResponse<std::vector<AnimeReview>>>();
}

std::vector<Relation> AnimeEndpoint::getRelations(int id) {
    auto j = fetchJson("/anime/" + std::to_string(id) + "/relations");
    return j["data"].get<std::vector<Relation>>();
}

ThemeSongs AnimeEndpoint::getThemes(int id) {
    auto j = fetchJson("/anime/" + std::to_string(id) + "/themes");
    return j["data"].get<ThemeSongs>();
}

std::vector<ExternalLink> AnimeEndpoint::getExternal(int id) {
    auto j = fetchJson("/anime/" + std::to_string(id) + "/external");
    return j["data"].get<std::vector<ExternalLink>>();
}

std::vector<StreamingLink> AnimeEndpoint::getStreaming(int id) {
    auto j = fetchJson("/anime/" + std::to_string(id) + "/streaming");
    return j["data"].get<std::vector<StreamingLink>>();
}

ApiResponse<std::vector<Anime>> AnimeEndpoint::search(const AnimeSearchParams& params) {
    auto j = fetchJson("/anime", params.toQueryParams());
    return j.get<ApiResponse<std::vector<Anime>>>();
}

} // namespace jikan
