#pragma once

#include <string>
#include "Song.h"

struct TitleComparator{
    bool operator()(const Song& song1, const Song& song2) const{
        return song1.get_title() < song2.get_title();
    }
};

struct ArtistComparator{
    bool operator()(const Song& song1, const Song& song2) const{
        return song1.get_artist() < song2.get_artist();
    }
};

struct AlbumComparator{
    bool operator()(const Song& song1, const Song& song2) const{
        return song1.get_album() < song2.get_album();
    }
};

struct DurationComparator{
    bool operator()(const Song& song1, const Song& song2) const{
        return song1.get_duration() < song2.get_duration();
    }
};

struct GenreComparator{
    bool operator()(const Song& song1, const Song& song2) const{
        return song1.get_genre() < song2.get_genre();
    }
};

//Reverse

struct reverseTitleComparator{
    bool operator()(const Song& song1, const Song& song2) const{
        return song1.get_title() > song2.get_title();
    }
};

struct reverseArtistComparator{
    bool operator()(const Song& song1, const Song& song2) const{
        return song1.get_artist() > song2.get_artist();
    }
};

struct reverseAlbumComparator{
    bool operator()(const Song& song1, const Song& song2) const{
        return song1.get_album() > song2.get_album();
    }
};

struct reverseDurationComparator{
    bool operator()(const Song& song1, const Song& song2) const{
        return song1.get_duration() > song2.get_duration();
    }
};

struct reverseGenreComparator{
    bool operator()(const Song& song1, const Song& song2) const{
        return song1.get_genre() > song2.get_genre();
    }
};
