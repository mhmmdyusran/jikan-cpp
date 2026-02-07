# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [1.0.0] - 2024-02-07

### Added
- **Complete Jikan API v4 Coverage** - All 16 endpoint categories implemented:
  - Anime, Manga, Characters, People, Users
  - Seasons, Top, Schedule, Producers, Magazines
  - Clubs, Genres, Random, Reviews, Recommendations, Watch
  
- **Rate Limiting** - Thread-safe Token Bucket algorithm (3 requests/second)
  - Automatic rate limiting in Client
  - Blocking acquire, non-blocking tryAcquire, timeout support
  
- **Comprehensive Data Models** - Type-safe structs for all API responses
  - Full anime/manga details including characters, staff, episodes
  - User profiles, statistics, favorites, history
  - Null-safe JSON parsing for all types
  
- **Error Handling** - Custom exception hierarchy
  - `JikanException` (base)
  - `NotFoundException`, `RateLimitException`, `ApiException`
  - `NetworkException`, `ParseException`, `InvalidParameterException`
  
- **Build System** - Cross-platform Makefile
  - Static library (`libjikan-cpp.a`)
  - Shared library (`libjikan-cpp.so`)
  - Tests, examples, install/uninstall targets
  
- **Documentation**
  - Comprehensive README with usage examples
  - API documentation in headers
  - Example programs for common use cases

### Dependencies
- C++17 or later
- libcurl
- nlohmann/json (included in third_party/)

## [Unreleased]

### Planned
- CMake build support
- pkg-config integration
- Async/callback-based requests
- Response caching
- More comprehensive test coverage with mocked API responses
