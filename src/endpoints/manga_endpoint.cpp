#include "jikan/endpoints/manga_endpoint.hpp"
#include "jikan/exceptions.hpp"
#include "jikan/types/anime.hpp"  // For ForumTopic, Picture, MoreInfo

namespace jikan {

MangaEndpoint::MangaEndpoint(std::shared_ptr<HttpClient> http, std::shared_ptr<RateLimiter> limiter)
    : http_(std::move(http)), limiter_(std::move(limiter)) {}

json MangaEndpoint::fetchJson(const std::string& endpoint, const QueryParams& params) {
    limiter_->acquire();
    
    auto response = http_->get(endpoint, params);
    
    if (response.isNotFound()) {
        throw NotFoundException("Manga resource not found");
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

Manga MangaEndpoint::getById(int id) {
    auto j = fetchJson("/manga/" + std::to_string(id));
    return j["data"].get<Manga>();
}

Manga MangaEndpoint::getFullById(int id) {
    auto j = fetchJson("/manga/" + std::to_string(id) + "/full");
    return j["data"].get<Manga>();
}

std::vector<MangaCharacter> MangaEndpoint::getCharacters(int id) {
    auto j = fetchJson("/manga/" + std::to_string(id) + "/characters");
    return j["data"].get<std::vector<MangaCharacter>>();
}

ApiResponse<std::vector<MangaNews>> MangaEndpoint::getNews(int id, int page) {
    QueryParams params;
    params["page"] = std::to_string(page);
    auto j = fetchJson("/manga/" + std::to_string(id) + "/news", params);
    return j.get<ApiResponse<std::vector<MangaNews>>>();
}

std::vector<ForumTopic> MangaEndpoint::getForum(int id, const std::string& filter) {
    QueryParams params;
    if (!filter.empty()) params["filter"] = filter;
    auto j = fetchJson("/manga/" + std::to_string(id) + "/forum", params);
    return j["data"].get<std::vector<ForumTopic>>();
}

std::vector<Picture> MangaEndpoint::getPictures(int id) {
    auto j = fetchJson("/manga/" + std::to_string(id) + "/pictures");
    return j["data"].get<std::vector<Picture>>();
}

MangaStatistics MangaEndpoint::getStatistics(int id) {
    auto j = fetchJson("/manga/" + std::to_string(id) + "/statistics");
    return j["data"].get<MangaStatistics>();
}

MoreInfo MangaEndpoint::getMoreInfo(int id) {
    auto j = fetchJson("/manga/" + std::to_string(id) + "/moreinfo");
    return j["data"].get<MoreInfo>();
}

std::vector<MangaRecommendation> MangaEndpoint::getRecommendations(int id) {
    auto j = fetchJson("/manga/" + std::to_string(id) + "/recommendations");
    return j["data"].get<std::vector<MangaRecommendation>>();
}

ApiResponse<std::vector<MangaUserUpdate>> MangaEndpoint::getUserUpdates(int id, int page) {
    QueryParams params;
    params["page"] = std::to_string(page);
    auto j = fetchJson("/manga/" + std::to_string(id) + "/userupdates", params);
    return j.get<ApiResponse<std::vector<MangaUserUpdate>>>();
}

ApiResponse<std::vector<MangaReview>> MangaEndpoint::getReviews(int id, int page) {
    QueryParams params;
    params["page"] = std::to_string(page);
    auto j = fetchJson("/manga/" + std::to_string(id) + "/reviews", params);
    return j.get<ApiResponse<std::vector<MangaReview>>>();
}

std::vector<Relation> MangaEndpoint::getRelations(int id) {
    auto j = fetchJson("/manga/" + std::to_string(id) + "/relations");
    return j["data"].get<std::vector<Relation>>();
}

std::vector<ExternalLink> MangaEndpoint::getExternal(int id) {
    auto j = fetchJson("/manga/" + std::to_string(id) + "/external");
    return j["data"].get<std::vector<ExternalLink>>();
}

ApiResponse<std::vector<Manga>> MangaEndpoint::search(const MangaSearchParams& params) {
    auto j = fetchJson("/manga", params.toQueryParams());
    return j.get<ApiResponse<std::vector<Manga>>>();
}

} // namespace jikan
