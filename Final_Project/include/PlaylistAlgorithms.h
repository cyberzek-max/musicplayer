#pragma once

#include "LinkedList.h"
#include "MediaContainer.h"
#include "Song.h"
#include <string>

using namespace std;

class PlaylistAlgorithms{
public:
    //linkedlist
    static void sortByTitle(Linkedlist& library, bool ascending=true);
    static void sortByArtist(Linkedlist& library, bool ascending=true);
    static void sortByDuration(Linkedlist& library, bool ascending=true);
    static void shuffleLibrary(Linkedlist& library);
    
    static Linkedlist searchByTitle(const Linkedlist& library, const string& keyword);
    static Linkedlist filterByGenre(const Linkedlist& library, const string& genre);
    
    //Media Container
    static void sortPlaylistByTitle(MediaContainer<Song>& playlist, bool ascending=true);
    static void sortPlaylistByArtist(MediaContainer<Song>& playlist, bool ascending=true);
    static void sortPlaylistByDuration(MediaContainer<Song>& playlist, bool ascending=true);
    static void shufflePlaylist(MediaContainer<Song>& playlist);

    static MediaContainer<Song> searchPlaylistByTitle(const MediaContainer<Song>& playlist, const string& keyword);
    static MediaContainer<Song> filterPlaylistByGenre(const MediaContainer<Song>& playlist, const string& genre);

    //Statistics
    static int getTotalDuration(const Linkedlist& library);
    static int getPlaylistDuration(const MediaContainer<Song>& playlist);
    
};