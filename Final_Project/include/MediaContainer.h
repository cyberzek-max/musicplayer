#pragma once

#include <vector>
#include <stdexcept>
#include <algorithm>       // Needed for std::find
#include <cstddef>         // for std::size_t
#include "Song.h"
// Generic version (unchanged, fine)
template <typename T>
class MediaContainer {
private:
    std::vector<T> items;

public:
    void add(const T& item) { items.push_back(item); }

    bool remove(const T& item) {
        auto it = std::find(items.begin(), items.end(), item);
        if (it != items.end()) {
            items.erase(it);
            return true;
        }
        return false;
    }

    T& get(std::size_t index) {
        if (index >= items.size()) throw std::out_of_range("Index out of range");
        return items[index];
    }

    const T& get(std::size_t index) const {
        if (index >= items.size()) throw std::out_of_range("Index out of range");
        return items[index];
    }

    std::size_t size() const { return items.size(); }
    bool isEmpty() const { return items.empty(); }
    void clear() { items.clear(); }

    // Proper const + non-const iterators
    auto begin()        { return items.begin(); }
    auto begin()  const { return items.cbegin(); }
    auto end()          { return items.end(); }
    auto end()    const { return items.cend(); }
};

// Specialization for Song
// Full specialization for Song
template <>
class MediaContainer<Song> {
private:
    std::vector<Song> songs;
    int totalDuration = 0;  // total in seconds

    void updateDuration(int change) {
        totalDuration = std::max(0, totalDuration + change);
    }

public:
    // === Add song ===
    void add(const Song& song) {
        songs.push_back(song);
        updateDuration(song.get_duration_seconds());
    }

    // === Remove song (by value using Song::operator== which compares ID) ===
    bool remove(const Song& song) {
        auto it = std::find(songs.begin(), songs.end(), song);
        if (it != songs.end()) {
            updateDuration(-it->get_duration_seconds());
            songs.erase(it);
            return true;
        }
        return false;
    }

    // === Get song by index – non-const ===
    Song& get(std::size_t index) {
        if (index >= songs.size())
            throw std::out_of_range("Song index out of range");
        return songs[index];
    }

    // === Get song by index – const version (CRITICAL!) ===
    const Song& get(std::size_t index) const {
        if (index >= songs.size())
            throw std::out_of_range("Song index out of range");
        return songs[index];
    }

    // === Total duration in seconds ===
    int getTotalDuration() const {
        return totalDuration;
    }

    // === Basic container methods ===
    std::size_t size() const { return songs.size(); }
    bool isEmpty() const { return songs.empty(); }

    void clear() {
        songs.clear();
        totalDuration = 0;
    }

    // === Proper iterators (both const and non-const) ===
    auto begin()       { return songs.begin(); }
    auto begin() const { return songs.cbegin(); }
    auto end()         { return songs.end(); }
    auto end()   const { return songs.cend(); }

    // Optional: cbegin/cend (nice to have)
    auto cbegin() const { return songs.cbegin(); }
    auto cend()   const { return songs.cend(); }
};