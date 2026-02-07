/**
 * @file basic_usage.cpp
 * @brief Basic usage example for Jikan C++ Library
 * 
 * Compile with:
 * g++ -std=c++17 basic_usage.cpp -I../include -I../third_party -L../build/lib -ljikan -lcurl -o basic_usage
 */

#include <jikan/jikan.hpp>
#include <iostream>
#include <iomanip>

int main() {
    try {
        // Create client with default settings (rate limiting is automatic)
        jikan::Client client;
        
        std::cout << "=== Jikan C++ Library - Basic Usage ===\n\n";
        
        // Example 1: Get anime by ID
        std::cout << "1. Getting anime by ID (Cowboy Bebop, ID: 1)...\n";
        auto anime = client.anime().getById(1);
        std::cout << "   Title: " << anime.title << "\n";
        if (anime.title_english) std::cout << "   English: " << *anime.title_english << "\n";
        if (anime.score) std::cout << "   Score: " << *anime.score << "\n";
        if (anime.episodes) std::cout << "   Episodes: " << *anime.episodes << "\n";
        if (anime.status) std::cout << "   Status: " << *anime.status << "\n";
        std::cout << "   Members: " << anime.members << "\n";
        std::cout << "\n";
        
        // Example 2: Get anime characters
        std::cout << "2. Getting characters from anime...\n";
        auto characters = client.anime().getCharacters(1);
        std::cout << "   Found " << characters.size() << " characters:\n";
        for (size_t i = 0; i < std::min(characters.size(), size_t(5)); i++) {
            std::cout << "   - " << characters[i].character.name 
                      << " (" << characters[i].role << ")\n";
        }
        std::cout << "\n";
        
        // Example 3: Search anime
        std::cout << "3. Searching for 'Naruto'...\n";
        jikan::AnimeSearchParams params;
        params.q = "Naruto";
        params.type = "tv";
        params.limit = 5;
        
        auto searchResults = client.anime().search(params);
        std::cout << "   Found " << searchResults.pagination.items.total << " results:\n";
        for (const auto& a : searchResults.data) {
            std::cout << "   - " << a.title;
            if (a.score) std::cout << " (Score: " << *a.score << ")";
            std::cout << "\n";
        }
        std::cout << "\n";
        
        // Example 4: Get top anime
        std::cout << "4. Getting top 5 anime...\n";
        jikan::TopAnimeParams topParams;
        topParams.limit = 5;
        
        auto topAnime = client.top().getTopAnime(topParams);
        for (size_t i = 0; i < topAnime.data.size(); i++) {
            std::cout << "   " << (i + 1) << ". " << topAnime.data[i].title;
            if (topAnime.data[i].score) {
                std::cout << " - " << std::fixed << std::setprecision(2) 
                          << *topAnime.data[i].score;
            }
            std::cout << "\n";
        }
        std::cout << "\n";
        
        // Example 5: Get random anime
        std::cout << "5. Getting random anime...\n";
        auto randomAnime = client.random().getAnime();
        std::cout << "   Title: " << randomAnime.title << "\n";
        if (randomAnime.score) std::cout << "   Score: " << *randomAnime.score << "\n";
        std::cout << "\n";
        
        std::cout << "=== All examples completed successfully! ===\n";
        
    } catch (const jikan::NotFoundException& e) {
        std::cerr << "Not found: " << e.what() << std::endl;
        return 1;
    } catch (const jikan::RateLimitException& e) {
        std::cerr << "Rate limited: " << e.what() << std::endl;
        return 1;
    } catch (const jikan::ApiException& e) {
        std::cerr << "API error: " << e.what() << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
