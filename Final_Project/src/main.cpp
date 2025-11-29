#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include "../include/FileIOManager.h"
#include "../include/PlaylistAlgorithms.h"
#include "../include/Playlist.h"
#include "../include/LinkedList.h"

using namespace std;

// Helper: convert Linkedlist → MediaContainer<Song>
MediaContainer<Song> listToContainer(const Linkedlist& list) {
    MediaContainer<Song> container;
    const Node* cur = list.get_head();
    while (cur) {
        container.add(cur->song);
        cur = cur->next;
    }
    return container;
}

// Helper: format duration (seconds → "MM:SS")
string formatDuration(int seconds) {
    int mins = seconds / 60;
    int secs = seconds % 60;
    return to_string(mins) + ":" + (secs < 10 ? "0" : "") + to_string(secs);
}

void displayMenu(int librarySize, int playlistSize) {
    cout << "\n";
    cout << "╔════════════════════════════════════════════════════════════╗\n";
    cout << "║      MUSIC LIBRARY MANAGER (CLI)                           ║\n";
    cout << "║      Library: " << setw(4) << librarySize 
         << " track(s)   |   Playlist: " << setw(4) << playlistSize << " track(s)  ║\n";
    cout << "╚════════════════════════════════════════════════════════════╝\n\n";

    cout << "┌────────────────────────── MAIN MENU ───────────────────────┐\n";
    cout << "│  [1]  Show Library                                         │\n";
    cout << "│  [2]  Show Current Playlist                                │\n";
    cout << "│  [3]  Add Song to Playlist (by ID)                         │\n";
    cout << "│  [4]  Sort Library by Title                                │\n";
    cout << "│  [5]  Sort Playlist by Duration                            │\n";
    cout << "│  [6]  Shuffle Library                                      │\n";
    cout << "│  [7]  Search Library (by title keyword)                    │\n";
    cout << "│  [8]  Filter Playlist by Genre                             │\n";
    cout << "│  [9]  Save Current Playlist to CSV                         │\n";
    cout << "│  [0]  Exit                                                 │\n";
    cout << "└────────────────────────────────────────────────────────────┘\n";
    cout << "Type option number and press ENTER: ";
}

int main() {
    File_IO_Manager io;
    Linkedlist library;
    Playlist currentPlaylist("My Playlist", "Created by CLI", "2025-11-26", "You", "mixed");

    cout << "\n";
    cout << "          ███╗   ███╗██╗   ██╗███████╗██╗ ██████╗        \n";
    cout << "          ████╗ ████║██║   ██║██╔════╝██║██╔═══██╗       \n";
    cout << "          ██╔████╔██║██║   ██║█████╗  ██║██║   ██║       \n";
    cout << "          ██║╚██╔╝██║██║   ██║██╔══╝  ██║██║   ██║       \n";
    cout << "          ██║ ╚═╝ ██║╚██████╔╝██║     ██║╚██████╔╝       \n";
    cout << "          ╚═╝     ╚═╝ ╚═════╝ ╚═╝     ╚═╝ ╚═════╝        \n";
    cout << "     -------------------------------------------------     \n";
    cout << "             MUSIC LIBRARY MANAGER  •  v1.0              \n";
    cout << "     -------------------------------------------------     \n\n";

    cout << "   A cozy command line space for curating your playlists.\n";
    cout << "   • Use numeric shortcuts to navigate the menu below.\n";
    cout << "   • Your songs are loaded from: csv/library.csv\n";
    cout << "   • Saved playlists are written as .csv files in /csv.\n\n";

    // Load library
    try {
        library = io.loadLibrary("csv/library.csv");
        cout << "[OK] Loaded " << library.Size() << " songs from csv/library.csv\n";
    } catch (const exception& e) {
        cout << "[WARN] Could not load library.csv → starting with empty library\n";
        cout << "       Error: " << e.what() << "\n";
    }

    while (true) {
        displayMenu(library.Size(), currentPlaylist.getTrackCount());

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\n[ERROR] Invalid input! Please enter a number.\n";
            continue;
        }
        cin.ignore(); // clear newline

        if (choice == 0) {
            cout << "\nThank you for using Music Manager! Goodbye.\n\n";
            break;
        }

        // ════════════════════════════════════════════════════
        // 1. SHOW LIBRARY
        // ════════════════════════════════════════════════════
        if (choice == 1) {
            cout << "\n╔═══════════════════════════════════════╗\n";
            cout << "║          MUSIC LIBRARY                ║\n";
            cout << "╚═══════════════════════════════════════╝\n";
            
            if (library.isEmpty()) {
                cout << "[INFO] Library is empty.\n";
                continue;
            }

            const Node* cur = library.get_head();
            int i = 1;
            cout << left << setw(4) << "No" << setw(6) << "ID" 
                 << setw(30) << "Title" << setw(20) << "Artist" 
                 << "Duration\n";
            cout << string(80, '-') << "\n";

            while (cur) {
                cout << left << setw(4) << i++ 
                     << setw(6) << cur->song.get_id()
                     << setw(30) << (cur->song.get_title().length() > 28 ? 
                                     cur->song.get_title().substr(0, 25) + "..." : 
                                     cur->song.get_title())
                     << setw(20) << (cur->song.get_artist().length() > 18 ? 
                                     cur->song.get_artist().substr(0, 15) + "..." : 
                                     cur->song.get_artist())
                     << formatDuration(cur->song.get_duration_seconds()) << "\n";
                cur = cur->next;
            }
            cout << "\n";
        }

        // ════════════════════════════════════════════════════
        // 2. SHOW PLAYLIST
        // ════════════════════════════════════════════════════
        else if (choice == 2) {
            cout << "\n╔═══════════════════════════════════════╗\n";
            cout << "║       CURRENT PLAYLIST                ║\n";
            cout << "╚═══════════════════════════════════════╝\n";
            cout << currentPlaylist << "\n";
        }

        // ════════════════════════════════════════════════════
        // 3. ADD SONG BY ID
        // ════════════════════════════════════════════════════
        else if (choice == 3) {
            if (library.isEmpty()) {
                cout << "\n[ERROR] Library is empty! Load songs first.\n";
                continue;
            }

            cout << "\nEnter Song ID: ";
            int id;
            if (!(cin >> id)) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "[ERROR] Invalid ID!\n";
                continue;
            }
            cin.ignore();

            const Node* cur = library.get_head();
            bool found = false;
            while (cur) {
                if (cur->song.get_id() == id) {
                    currentPlaylist.addSong(cur->song);
                    cout << "[OK] Added \"" << cur->song.get_title() 
                         << "\" by " << cur->song.get_artist() << "\n";
                    found = true;
                    break;
                }
                cur = cur->next;
            }
            if (!found) {
                cout << "[ERROR] Song ID " << id << " not found in library!\n";
            }
        }

        // ════════════════════════════════════════════════════
        // 4. SORT LIBRARY BY TITLE
        // ════════════════════════════════════════════════════
        else if (choice == 4) {
            if (library.isEmpty()) {
                cout << "\n[ERROR] Library is empty!\n";
                continue;
            }

            cout << "\nSort order:\n";
            cout << "  1. Ascending (A→Z)\n";
            cout << "  2. Descending (Z→A)\n";
            cout << "Choose: ";
            
            int sortOrder;
            if (!(cin >> sortOrder) || (sortOrder != 1 && sortOrder != 2)) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "[WARN] Invalid choice! Using ascending order.\n";
                sortOrder = 1;
            }
            cin.ignore();

            PlaylistAlgorithms::sortByTitle(library, sortOrder == 1);
            cout << "[OK] Library sorted by title (" 
                 << (sortOrder == 1 ? "A→Z" : "Z→A") << ")!\n";
        }

        // ════════════════════════════════════════════════════
        // 5. SORT PLAYLIST BY DURATION
        // ════════════════════════════════════════════════════
        else if (choice == 5) {
            if (currentPlaylist.isEmpty()) {
                cout << "\n[ERROR] Playlist is empty!\n";
                continue;
            }

            cout << "\nSort order:\n";
            cout << "  1. Shortest first\n";
            cout << "  2. Longest first\n";
            cout << "Choose: ";
            
            int sortOrder;
            if (!(cin >> sortOrder) || (sortOrder != 1 && sortOrder != 2)) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "[WARN] Invalid choice! Using longest first.\n";
                sortOrder = 2;
            }
            cin.ignore();

            MediaContainer<Song> plSongs;
            for (const auto& song : currentPlaylist) {
                plSongs.add(song);
            }
            
            PlaylistAlgorithms::sortPlaylistByDuration(plSongs, sortOrder == 1);
            
            currentPlaylist.clearSongs();
            for (const auto& s : plSongs) {
                currentPlaylist.addSong(s);
            }
            
            cout << "[OK] Playlist sorted by duration (" 
                 << (sortOrder == 1 ? "shortest" : "longest") << " first)!\n";
        }

        // ════════════════════════════════════════════════════
        // 6. SHUFFLE LIBRARY
        // ════════════════════════════════════════════════════
        else if (choice == 6) {
            if (library.isEmpty()) {
                cout << "\n[ERROR] Library is empty!\n";
                continue;
            }

            PlaylistAlgorithms::shuffleLibrary(library);
            cout << "[OK] Library shuffled randomly!\n";
        }

        // ════════════════════════════════════════════════════
        // 7. SEARCH LIBRARY BY TITLE
        // ════════════════════════════════════════════════════
        else if (choice == 7) {
            if (library.isEmpty()) {
                cout << "\n[ERROR] Library is empty!\n";
                continue;
            }

            cout << "\nEnter search keyword: ";
            string keyword;
            getline(cin, keyword);
            
            if (keyword.empty()) {
                cout << "[ERROR] Search keyword cannot be empty!\n";
                continue;
            }

            auto temp = listToContainer(library);
            auto results = PlaylistAlgorithms::searchPlaylistByTitle(temp, keyword);
            
            cout << "\n[SEARCH] Found " << results.size() << " song(s) matching \"" 
                 << keyword << "\":\n";
            
            if (results.size() == 0) {
                cout << "   No matches found.\n";
            } else {
                for (size_t i = 0; i < results.size(); ++i) {
                    cout << "   " << (i + 1) << ". " << results.get(i).get_title()
                         << " - " << results.get(i).get_artist() 
                         << " [" << results.get(i).get_genre() << "]\n";
                }
            }
            cout << "\n";
        }

        // ════════════════════════════════════════════════════
        // 8. FILTER PLAYLIST BY GENRE
        // ════════════════════════════════════════════════════
        else if (choice == 8) {
            if (currentPlaylist.isEmpty()) {
                cout << "\n[ERROR] Playlist is empty!\n";
                continue;
            }

            cout << "\nEnter genre to filter: ";
            string genre;
            getline(cin, genre);
            
            if (genre.empty()) {
                cout << "[ERROR] Genre cannot be empty!\n";
                continue;
            }

            MediaContainer<Song> plSongs;
            for (const auto& s : currentPlaylist) {
                plSongs.add(s);
            }
            
            auto filtered = PlaylistAlgorithms::filterPlaylistByGenre(plSongs, genre);

            cout << "\n[FILTER] Found " << filtered.size() << " song(s) in genre \"" 
                 << genre << "\":\n";
            
            if (filtered.size() == 0) {
                cout << "   No songs found in this genre.\n";
            } else {
                for (size_t i = 0; i < filtered.size(); ++i) {
                    cout << "   " << (i + 1) << ". " << filtered.get(i).get_title()
                         << " - " << filtered.get(i).get_artist() << "\n";
                }
            }
            cout << "\n";
        }

        // ════════════════════════════════════════════════════
        // 9. SAVE PLAYLIST
        // ════════════════════════════════════════════════════
        else if (choice == 9) {
            if (currentPlaylist.isEmpty()) {
                cout << "\n[ERROR] Playlist is empty! Nothing to save.\n";
                continue;
            }

            cout << "\nEnter filename (without .csv extension): ";
            string name;
            getline(cin, name);
            
            if (name.empty()) {
                name = "my_playlist";
                cout << "Using default name: " << name << "\n";
            }

            // Remove .csv if user included it
            if (name.find(".csv") != string::npos) {
                name = name.substr(0, name.find(".csv"));
            }

            try {
                bool saved = io.savePlaylist(currentPlaylist, "csv/" + name + ".csv");
                if (saved) {
                    cout << "[OK] Playlist saved successfully to csv/" << name << ".csv\n";
                } else {
                    cout << "[ERROR] Failed to save playlist!\n";
                }
            } catch (const exception& e) {
                cout << "[ERROR] Error saving playlist: " << e.what() << "\n";
            }
        }

        // ════════════════════════════════════════════════════
        // INVALID OPTION
        // ════════════════════════════════════════════════════
        else {
            cout << "\n[ERROR] Invalid option! Please choose 0-9.\n";
        }
    }

    return 0;
}