/**
 * @file search_example.cpp
 * @brief Advanced search example for Jikan C++ Library
 * 
 * Demonstrates various search capabilities
 */

#include <jikan/jikan.hpp>
#include <iostream>

void printSeparator() {
    std::cout << std::string(50, '-') << "\n";
}

int main() {
    try {
        jikan::Client client;
        
        std::cout << "\n=== Jikan C++ Library - Search Examples ===\n\n";
        
        // Search anime with multiple filters
        printSeparator();
        std::cout << "1. Search Action TV anime with score >= 8:\n";
        printSeparator();
        
        jikan::AnimeSearchParams animeParams;
        animeParams.type = "tv";
        animeParams.min_score = 8.0;
        animeParams.genres = "1";  // Action genre
        animeParams.order_by = "score";
        animeParams.sort = "desc";
        animeParams.limit = 5;
        animeParams.sfw = true;
        
        auto animeResults = client.anime().search(animeParams);
        for (const auto& a : animeResults.data) {
            std::cout << "  " << a.title;
            if (a.score) std::cout << " [" << *a.score << "]";
            if (a.episodes) std::cout << " (" << *a.episodes << " eps)";
            std::cout << "\n";
        }
        
        // Search manga
        printSeparator();
        std::cout << "\n2. Search top-rated Manga:\n";
        printSeparator();
        
        jikan::MangaSearchParams mangaParams;
        mangaParams.type = "manga";
        mangaParams.order_by = "score";
        mangaParams.sort = "desc";
        mangaParams.limit = 5;
        
        auto mangaResults = client.manga().search(mangaParams);
        for (const auto& m : mangaResults.data) {
            std::cout << "  " << m.title;
            if (m.score) std::cout << " [" << *m.score << "]";
            if (m.chapters) std::cout << " (" << *m.chapters << " ch)";
            std::cout << "\n";
        }
        
        // Search characters
        printSeparator();
        std::cout << "\n3. Search characters named 'Naruto':\n";
        printSeparator();
        
        jikan::CharacterSearchParams charParams;
        charParams.q = "Naruto";
        charParams.limit = 5;
        
        auto charResults = client.characters().search(charParams);
        for (const auto& c : charResults.data) {
            std::cout << "  " << c.name << " (Favorites: " << c.favorites << ")\n";
        }
        
        // Search people (voice actors)
        printSeparator();
        std::cout << "\n4. Search voice actors:\n";
        printSeparator();
        
        jikan::PeopleSearchParams peopleParams;
        peopleParams.q = "miyazaki";
        peopleParams.limit = 5;
        
        auto peopleResults = client.people().search(peopleParams);
        for (const auto& p : peopleResults.data) {
            std::cout << "  " << p.name;
            if (p.birthday) std::cout << " (Born: " << p.birthday->substr(0, 10) << ")";
            std::cout << "\n";
        }
        
        // Get current season
        printSeparator();
        std::cout << "\n5. Current season anime:\n";
        printSeparator();
        
        jikan::SeasonParams seasonParams;
        seasonParams.limit = 5;
        seasonParams.filter = "tv";
        
        auto currentSeason = client.seasons().getNow(seasonParams);
        for (const auto& a : currentSeason.data) {
            std::cout << "  " << a.title;
            if (a.score) std::cout << " [" << *a.score << "]";
            std::cout << "\n";
        }
        
        std::cout << "\n=== Search examples completed! ===\n\n";
        
    } catch (const jikan::JikanException& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
