#pragma once

#include<iostream>
#include<vector>
#include<fstream>
#include<string>
#include<sstream>
#include"Playlist.h"
#include"LinkedList.h"

using namespace std;

class File_IO_Manager{
private:
    string line;
    vector<string> split(string& line, char delimiter);
public:
    Linkedlist loadLibrary(const string& filename);
    bool savePlaylist(Playlist& playlist, const string& filename);
    Playlist loadPlaylist(const string& filename);
    bool validateFileFormat(const string& filename);
};