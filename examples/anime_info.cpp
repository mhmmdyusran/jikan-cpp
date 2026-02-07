/**
 * @file anime_info.cpp
 * @brief Simple example - Get detailed anime information
 * 
 * This example shows how to retrieve complete anime information
 * including characters, staff, and recommendations.
 * 
 * Compile: g++ -std=c++17 anime_info.cpp -I../include -I../third_party -L../build/lib -ljikan -lcurl -o anime_info
 * Run: ./anime_info 1  (where 1 is the anime MAL ID)
 */

#include <jikan/jikan.hpp>
#include <iostream>
#include <iomanip>

void printAnimeInfo(jikan::Client& client, int animeId) {
    std::cout << "\n=========================================\n";
    std::cout << "  Anime Information (ID: " << animeId << ")\n";
    std::cout << "=========================================\n\n";
    
    // Get basic anime info
    auto anime = client.anime().getById(animeId);
    
    std::cout << "📺 Title: " << anime.title << "\n";
    if (anime.title_english) std::cout << "   English: " << *anime.title_english << "\n";
    if (anime.title_japanese) std::cout << "   Japanese: " << *anime.title_japanese << "\n";
    
    std::cout << "\n";
    if (anime.type) std::cout << "📌 Type: " << *anime.type << "\n";
    if (anime.episodes) std::cout << "📺 Episodes: " << *anime.episodes << "\n";
    if (anime.status) std::cout << "📅 Status: " << *anime.status << "\n";
    if (anime.duration) std::cout << "⏱️  Duration: " << *anime.duration << "\n";
    if (anime.rating) std::cout << "🔞 Rating: " << *anime.rating << "\n";
    
    std::cout << "\n";
    if (anime.score) std::cout << "⭐ Score: " << std::fixed << std::setprecision(2) << *anime.score << "\n";
    if (anime.scored_by) std::cout << "   Scored by: " << *anime.scored_by << " users\n";
    if (anime.rank) std::cout << "🏆 Rank: #" << *anime.rank << "\n";
    if (anime.popularity) std::cout << "📈 Popularity: #" << *anime.popularity << "\n";
    std::cout << "👥 Members: " << anime.members << "\n";
    std::cout << "❤️  Favorites: " << anime.favorites << "\n";
    
    // Genres
    if (!anime.genres.empty()) {
        std::cout << "\n🏷️  Genres: ";
        for (size_t i = 0; i < anime.genres.size(); i++) {
            std::cout << anime.genres[i].name;
            if (i < anime.genres.size() - 1) std::cout << ", ";
        }
        std::cout << "\n";
    }
    
    // Studios
    if (!anime.studios.empty()) {
        std::cout << "🎬 Studios: ";
        for (size_t i = 0; i < anime.studios.size(); i++) {
            std::cout << anime.studios[i].name;
            if (i < anime.studios.size() - 1) std::cout << ", ";
        }
        std::cout << "\n";
    }
    
    // Synopsis
    if (anime.synopsis) {
        std::cout << "\n📝 Synopsis:\n";
        std::cout << anime.synopsis->substr(0, 300);
        if (anime.synopsis->length() > 300) std::cout << "...";
        std::cout << "\n";
    }
    
    // Get characters (top 5)
    std::cout << "\n👤 Main Characters:\n";
    auto characters = client.anime().getCharacters(animeId);
    int count = 0;
    for (const auto& ch : characters) {
        if (ch.role == "Main" && count < 5) {
            std::cout << "   - " << ch.character.name;
            if (!ch.voice_actors.empty()) {
                std::cout << " (CV: " << ch.voice_actors[0].person.name << ")";
            }
            std::cout << "\n";
            count++;
        }
    }
    
    // Get recommendations (top 3)
    std::cout << "\n💡 Recommendations:\n";
    auto recommendations = client.anime().getRecommendations(animeId);
    for (size_t i = 0; i < std::min(recommendations.size(), size_t(3)); i++) {
        std::cout << "   - " << recommendations[i].entry.title << "\n";
    }
    
    std::cout << "\n=========================================\n";
}

int main(int argc, char* argv[]) {
    int animeId = 1; // Default: Cowboy Bebop
    
    if (argc > 1) {
        animeId = std::stoi(argv[1]);
    }
    
    try {
        jikan::Client client;
        printAnimeInfo(client, animeId);
        
    } catch (const jikan::NotFoundException& e) {
        std::cerr << "Anime not found (ID: " << animeId << ")\n";
        return 1;
    } catch (const jikan::JikanException& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    
    return 0;
}
