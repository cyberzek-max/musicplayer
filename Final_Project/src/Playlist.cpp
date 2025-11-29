#include "../include/Playlist.h"
#include <iomanip>
#include <stdexcept>
#include <algorithm>

using namespace std;

bool Playlist::isValidString(const string& str) {
    return !str.empty();
}
Playlist::Playlist(const string& name,
                   const string& description,
                   const string& creationDate,
                   const string& creator,
                   const string& tag) {
    this->name = name;
    this->description = description;
    this->creationDate = creationDate;
    this->creator = creator;
    this->tag = tag;
}

//getters
const string& Playlist::getName() const        { return name; }
const string& Playlist::getDescription() const { return description; }
const string& Playlist::getCreationDate() const{ return creationDate; }
const string& Playlist::getCreator() const     { return creator; }
const string& Playlist::getTag() const         { return tag; }

int Playlist::getTrackCount() const {
    return static_cast<int>(songs.size());
}

int Playlist::getDuration() const {
    return songs.getTotalDuration();  
}

bool Playlist::isEmpty() const {
    return songs.isEmpty();
}

size_t Playlist::size() const {
    return songs.size();
}

//setters
void Playlist::setName(const string& name) {
    if (!isValidString(name))
        throw invalid_argument("Playlist name cannot be empty!");
    this->name = name;
}

void Playlist::setDescription(const string& description) {
    this->description = description;   
}

void Playlist::setCreationDate(const string& date) {
    this->creationDate = date;
}

void Playlist::setCreator(const string& creator) {
    if (!isValidString(creator))
        throw invalid_argument("Creator cannot be empty!");
    this->creator = creator;
}

void Playlist::setTag(const string& tag) {
    this->tag = tag;
}

void Playlist::addSong(const Song& song) {
    songs.add(song);
}

bool Playlist::removeSong(const Song& song) {
    return songs.remove(song);
}

void Playlist::clearSongs() {
    songs.clear();
}

Playlist Playlist::operator+(const Song& song) const {
    Playlist copy = *this;
    copy.addSong(song);
    return copy;
}

Playlist Playlist::operator+(const Playlist& other) const {
    Playlist copy = *this;
    for (const Song& s : other)
        copy.addSong(s);
    return copy;
}

Playlist& Playlist::operator+=(const Song& song) {
    addSong(song);
    return *this;
}

Playlist& Playlist::operator+=(const Playlist& other) {
    for (const Song& s : other)
        addSong(s);
    return *this;
}

bool Playlist::operator==(const Playlist& other) const {
    return name == other.name && creator == other.creator;
}

bool Playlist::operator!=(const Playlist& other) const {
    return !(*this == other);
}

Song& Playlist::operator[](size_t index) {
    return songs.get(index);
}

const Song& Playlist::operator[](size_t index) const {
    return songs.get(index);
}

ostream& operator<<(ostream& os, const Playlist& playlist) {
    os << "Playlist: " << playlist.name << endl;
    os << "By: " << playlist.creator << endl;
    os << "Songs: " << playlist.getTrackCount() << endl;

    int totalSeconds = playlist.getDuration();
    int minutes = totalSeconds / 60;
    int seconds = totalSeconds % 60;
    os << "Total time: " << minutes << " min " << seconds << " sec" << endl;

    if (playlist.isEmpty()) {
        os << "Empty playlist" << endl;
    } else {
        for (size_t i = 0; i < playlist.songs.size(); ++i) {
            const Song& s = playlist.songs.get(i);
            os << (i + 1) << ". " << s.get_title()
               << " - " << s.get_artist() << endl;
        }
    }

    return os;
}