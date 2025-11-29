#pragma once

#include<iostream>
#include<string>
#include<stdexcept>

using namespace std;

class Song {
private:
    int id;
    string title;
    string artist;
    string album;
    float duration_min;
    int duration_seconds;
    string genre;
    string fileFormat;

public:
    Song(int ID, string t, string artst, string albm, float dur_min, string gnr, string format);
    Song();

    //getters
    const int& get_id() const;
    const string& get_title() const;
    const string& get_artist() const;
    const string& get_album() const;
    const int get_duration_seconds() const;
    const float& get_duration() const;
    const string& get_genre() const;
    const string& get_fileFormat() const;

    //setters
    void set_title(string t);
    void set_artist(string artst);
    void set_album(string albm);
    void set_genre(string gnr);
    void set_fileFormat(string format);

    //operators
    bool operator==(const Song& other) const;
    bool operator!=(const Song& other) const;
    
    void display() const;
};