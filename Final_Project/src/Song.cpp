#include "../include/Song.h"

using namespace std;

Song::Song(int ID, string t, string artst, string albm, float dur_min, string gnr, string format) :
    id(ID), title(t), artist(artst), album(albm), duration_min(dur_min), genre(gnr), fileFormat(format) {
    if (title.empty() || artist.empty() || album.empty() || genre.empty() || fileFormat.empty()
        || id <= 0 || duration_min < 0)
        throw invalid_argument("Invalid song parameters: empty fields or negative Duration or ID!");
    
    int minutes = static_cast<int>(dur_min);
    int seconds = static_cast<int>((dur_min - minutes) * 60 + 0.5f);
    duration_seconds = minutes * 60 + seconds;
}

Song::Song() {
    id = 1;
    title = "Unknown";
    artist = "Unknown";
    album = "Unknown";
    duration_min = 0;
    genre = "Unknown";
    fileFormat = "Unknown";
}

//getters
const int& Song::get_id() const{
    return id;
}

const string& Song::get_title() const{
    return title;
}

const string& Song::get_artist() const{
    return artist;
}

const string& Song::get_album() const{
    return album;
}

const int Song::get_duration_seconds() const {
    return duration_seconds;
}

const float& Song::get_duration() const{
    return duration_min;
}

const string& Song::get_genre() const{
    return genre;
}

const string& Song::get_fileFormat() const{
    return fileFormat;
}


//setters
void Song::set_title(string t) {
    if (t.empty()) throw invalid_argument("Title can't be empty!");
    title = t;
}

void Song::set_artist(string artst) {
    if (artst.empty()) throw invalid_argument("Artist name can't be empty!");
    artist = artst;
}

void Song::set_album(string albm) {
    if (albm.empty()) throw invalid_argument("Album name can't be empty!");
    album = albm;
}

void Song::set_genre(string gnr) {
    if (gnr.empty()) throw invalid_argument("Genre name can't be empty!");
    genre = gnr;
}

void Song::set_fileFormat(string format) {
    if (format.empty()) throw invalid_argument("Format can't be empty !");
    fileFormat = format;
}

//Operators
bool Song::operator==(const Song& other) const{
    return id == other.id;
}

bool Song::operator!=(const Song& other) const{
    return !(*this == other);
}

void Song::display() const {
    cout      << "Title: " << title << '\n'
              << "Artist: " << artist << '\n'
              << "Album: " << album << '\n'
              << "Duration: " << duration_min << '\n'
              << "Genre: " << genre << '\n'
              << "File format: " << fileFormat << "\n\n";
}
