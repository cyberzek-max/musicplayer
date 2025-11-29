// src/PlaylistAlgorithms.cpp
#include "../include/PlaylistAlgorithms.h"
#include "../include/Comparators.h"
#include <algorithm>
#include <random>
#include <chrono>
#include <cctype>
#include <vector>

using namespace std;

// Helper: case-insensitive contains
bool containsIgnoreCase(const string& str, const string& substr) {
    string s1 = str, s2 = substr;
    transform(s1.begin(), s1.end(), s1.begin(), ::tolower);
    transform(s2.begin(), s2.end(), s2.begin(), ::tolower);
    return s1.find(s2) != string::npos;
}

// Helper: convert Linkedlist → vector<Song>
vector<Song> listToVector(const Linkedlist& list) {
    vector<Song> vec;
    const Node* current = list.get_head();
    while (current != nullptr) {
        vec.push_back(current->song);
        current = current->next;
    }
    return vec;
}

// === LIBRARY ALGORITHMS (Linkedlist) ===

void PlaylistAlgorithms::sortByTitle(Linkedlist& library, bool ascending) {
    vector<Song> songs = listToVector(library);
    if (ascending) {
        sort(songs.begin(), songs.end(), TitleComparator());
    } else {
        sort(songs.begin(), songs.end(), reverseTitleComparator());
    }
    library.Clear();
    for (const Song& s : songs) {
        library.add_back(s);
    }
}

void PlaylistAlgorithms::sortByArtist(Linkedlist& library, bool ascending) {
    vector<Song> songs = listToVector(library);
    if (ascending) {
        sort(songs.begin(), songs.end(), ArtistComparator());
    } else {
        sort(songs.begin(), songs.end(), reverseArtistComparator());
    }
    library.Clear();
    for (const Song& s : songs) {
        library.add_back(s);
    }
}

void PlaylistAlgorithms::sortByDuration(Linkedlist& library, bool ascending) {
    vector<Song> songs = listToVector(library);
    if (ascending) {
        sort(songs.begin(), songs.end(), DurationComparator());
    } else {
        sort(songs.begin(), songs.end(), reverseDurationComparator());
    }
    library.Clear();
    for (const Song& s : songs) {
        library.add_back(s);
    }
}

void PlaylistAlgorithms::shuffleLibrary(Linkedlist& library) {
    vector<Song> songs = listToVector(library);
    unsigned seed = chrono::system_clock::now().time_since_epoch().count();
    shuffle(songs.begin(), songs.end(), default_random_engine(seed));
    library.Clear();
    for (const Song& s : songs) {
        library.add_back(s);
    }
}

// FIXED: These were missing!
Linkedlist PlaylistAlgorithms::searchByTitle(const Linkedlist& library, const string& keyword) {
    Linkedlist result;
    const Node* current = library.get_head();
    while (current != nullptr) {
        if (containsIgnoreCase(current->song.get_title(), keyword)) {
            result.add_back(current->song);
        }
        current = current->next;
    }
    return result;
}

Linkedlist PlaylistAlgorithms::filterByGenre(const Linkedlist& library, const string& genre) {
    Linkedlist result;
    const Node* current = library.get_head();
    while (current != nullptr) {
        if (containsIgnoreCase(current->song.get_genre(), genre)) {
            result.add_back(current->song);
        }
        current = current->next;
    }
    return result;
}

int PlaylistAlgorithms::getTotalDuration(const Linkedlist& library) {
    int total = 0;
    const Node* current = library.get_head();
    while (current != nullptr) {
        total += current->song.get_duration_seconds();
        current = current->next;
    }
    return total;
}

// === PLAYLIST ALGORITHMS (MediaContainer<Song>) ===

void PlaylistAlgorithms::sortPlaylistByTitle(MediaContainer<Song>& playlist, bool ascending) {
    if (ascending) {
        sort(playlist.begin(), playlist.end(), TitleComparator());
    } else {
        sort(playlist.begin(), playlist.end(), reverseTitleComparator());
    }
}

void PlaylistAlgorithms::sortPlaylistByArtist(MediaContainer<Song>& playlist, bool ascending) {
    if (ascending) {
        sort(playlist.begin(), playlist.end(), ArtistComparator());
    } else {
        sort(playlist.begin(), playlist.end(), reverseArtistComparator());
    }
}

void PlaylistAlgorithms::sortPlaylistByDuration(MediaContainer<Song>& playlist, bool ascending) {
    if (ascending) {
        sort(playlist.begin(), playlist.end(), DurationComparator());
    } else {
        sort(playlist.begin(), playlist.end(), reverseDurationComparator());
    }
}

void PlaylistAlgorithms::shufflePlaylist(MediaContainer<Song>& playlist) {
    unsigned seed = chrono::system_clock::now().time_since_epoch().count();
    shuffle(playlist.begin(), playlist.end(), default_random_engine(seed));
}

MediaContainer<Song> PlaylistAlgorithms::searchPlaylistByTitle(const MediaContainer<Song>& playlist, const string& keyword) {
    MediaContainer<Song> result;
    for (const Song& song : playlist) {
        if (containsIgnoreCase(song.get_title(), keyword)) {
            result.add(song);
        }
    }
    return result;
}

MediaContainer<Song> PlaylistAlgorithms::filterPlaylistByGenre(const MediaContainer<Song>& playlist, const string& genre) {
    MediaContainer<Song> result;
    for (const Song& song : playlist) {
        if (containsIgnoreCase(song.get_genre(), genre)) {
            result.add(song);
        }
    }
    return result;
}

int PlaylistAlgorithms::getPlaylistDuration(const MediaContainer<Song>& playlist) {
    return playlist.getTotalDuration();
}