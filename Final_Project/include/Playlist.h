#pragma once

#include "Song.h"
#include "MediaContainer.h"
#include <string>
#include <iostream>
#include <string>

using namespace std;

class Playlist {
public:
    // Constructors
    explicit Playlist(const string& name = "", 
                     const string& description = "",
                     const string& creationDate = "",
                     const string& creator = "",
                     const string& tag = "");
    
    // Getters
    const string& getName() const;
    const string& getDescription() const;
    const string& getCreationDate() const;
    const string& getCreator() const;
    const string& getTag() const;

    int getTrackCount() const;
    int getDuration() const;
    bool isEmpty() const;
    size_t size() const;
    
    // Setters with validation
    void setName(const string& name);
    void setDescription(const string& description);
    void setCreationDate(const string& date);
    void setCreator(const string& creator);
    void setTag(const string& tag);
    
    // Song management
    void addSong(const Song& song);
    bool removeSong(const Song& song);
    void clearSongs();
    
    // Operators
    Playlist operator+(const Song& song) const;
    Playlist operator+(const Playlist& other) const;

    Playlist& operator+=(const Song& song);
    Playlist& operator+=(const Playlist& other);

    bool operator==(const Playlist& other) const;
    bool operator!=(const Playlist& other) const;
    
    Song& operator[](size_t index);
    const Song& operator[](size_t index) const;
    
    // Iterators
    auto begin() {
        return songs.begin();
    }

    auto end() {
        return songs.end();
    }

    auto begin() const {
        return songs.cbegin();
    }

    auto end() const {
        return songs.cend();
    }
    
    // Friend functions
    friend ostream& operator<<(ostream& os, const Playlist& playlist);

private:
    string name;
    string description;
    string creationDate;
    string creator;
    string tag;
    MediaContainer<Song> songs;
    
    // Helper for parameter validation
    static bool isValidString(const string& str);
};