/**
 * @file test_exceptions.cpp
 * @brief Unit tests for exception classes
 */

#include "jikan/exceptions.hpp"

TEST(Exception_JikanException) {
    jikan::JikanException ex("Test error");
    std::string msg = ex.what();
    ASSERT(msg.find("Test error") != std::string::npos);
    return true;
}

TEST(Exception_NotFoundException) {
    jikan::NotFoundException ex(123, "Anime");
    std::string msg = ex.what();
    ASSERT(msg.find("123") != std::string::npos);
    ASSERT(msg.find("Anime") != std::string::npos);
    return true;
}

TEST(Exception_RateLimitException) {
    jikan::RateLimitException ex(30);
    ASSERT_EQ(ex.getRetryAfter(), 30);
    std::string msg = ex.what();
    ASSERT(msg.find("30") != std::string::npos);
    return true;
}

TEST(Exception_ApiException) {
    jikan::ApiException ex(500, "Internal Server Error");
    ASSERT_EQ(ex.getStatusCode(), 500);
    std::string msg = ex.what();
    ASSERT(msg.find("500") != std::string::npos);
    return true;
}

TEST(Exception_NetworkException) {
    jikan::NetworkException ex("Connection timeout");
    std::string msg = ex.what();
    ASSERT(msg.find("Network Error") != std::string::npos);
    ASSERT(msg.find("Connection timeout") != std::string::npos);
    return true;
}

TEST(Exception_ParseException) {
    jikan::ParseException ex("Invalid JSON");
    std::string msg = ex.what();
    ASSERT(msg.find("Parse Error") != std::string::npos);
    return true;
}

TEST(Exception_InvalidParameterException) {
    jikan::InvalidParameterException ex("ID must be positive");
    std::string msg = ex.what();
    ASSERT(msg.find("Invalid Parameter") != std::string::npos);
    return true;
}
