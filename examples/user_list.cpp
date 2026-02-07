/**
 * @file user_list.cpp
 * @brief User-related operations example
 * 
 * Demonstrates fetching user profiles, anime lists, and history
 */

#include <jikan/jikan.hpp>
#include <iostream>

int main() {
    try {
        jikan::Client client;
        
        std::cout << "\n=== Jikan C++ Library - User Examples ===\n\n";
        
        // Note: Replace "Nekomata1037" with a valid MAL username
        std::string username = "Nekomata1037";
        
        // Get user profile
        std::cout << "1. Getting user profile for '" << username << "'...\n";
        auto user = client.users().getByUsername(username);
        std::cout << "   Username: " << user.username << "\n";
        std::cout << "   URL: " << user.url << "\n";
        if (user.gender) std::cout << "   Gender: " << *user.gender << "\n";
        if (user.location) std::cout << "   Location: " << *user.location << "\n";
        if (user.joined) std::cout << "   Joined: " << user.joined->substr(0, 10) << "\n";
        std::cout << "\n";
        
        // Get user statistics
        std::cout << "2. Getting user statistics...\n";
        auto stats = client.users().getStatistics(username);
        std::cout << "   Anime Statistics:\n";
        std::cout << "     - Days Watched: " << stats.anime.days_watched << "\n";
        std::cout << "     - Mean Score: " << stats.anime.mean_score << "\n";
        std::cout << "     - Total Entries: " << stats.anime.total_entries << "\n";
        std::cout << "     - Episodes Watched: " << stats.anime.episodes_watched << "\n";
        std::cout << "   Manga Statistics:\n";
        std::cout << "     - Days Read: " << stats.manga.days_read << "\n";
        std::cout << "     - Total Entries: " << stats.manga.total_entries << "\n";
        std::cout << "\n";
        
        // Get user favorites
        std::cout << "3. Getting user favorites...\n";
        auto favorites = client.users().getFavorites(username);
        
        if (!favorites.anime.empty()) {
            std::cout << "   Favorite Anime:\n";
            for (size_t i = 0; i < std::min(favorites.anime.size(), size_t(3)); i++) {
                std::cout << "     - " << favorites.anime[i].title << "\n";
            }
        }
        
        if (!favorites.characters.empty()) {
            std::cout << "   Favorite Characters:\n";
            for (size_t i = 0; i < std::min(favorites.characters.size(), size_t(3)); i++) {
                std::cout << "     - " << favorites.characters[i].title << "\n";
            }
        }
        std::cout << "\n";
        
        // Get user history
        std::cout << "4. Getting recent history...\n";
        auto history = client.users().getHistory(username, "anime");
        std::cout << "   Recent activity:\n";
        for (size_t i = 0; i < std::min(history.size(), size_t(5)); i++) {
            std::cout << "     - " << history[i].entry.name 
                      << " (+" << history[i].increment << ")\n";
        }
        std::cout << "\n";
        
        std::cout << "=== User examples completed! ===\n\n";
        
    } catch (const jikan::NotFoundException& e) {
        std::cerr << "User not found: " << e.what() << std::endl;
        return 1;
    } catch (const jikan::JikanException& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
