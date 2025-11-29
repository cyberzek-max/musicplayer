#include <iostream>
#include <cassert>
#include "../include/FileIOManager.h"
#include "../include/Exceptions.h"

using namespace std;

int main() {
    cout << "=== Testing File I/O Manager ===\n\n";

    File_IO_Manager io;

    // Test 1: Load real library.csv
    try {
        Linkedlist library = io.loadLibrary("./csv/library.csv");
        cout << "Loaded library.csv successfully!\n";
        cout << "Total songs: " << library.Size() << endl;
        assert(library.Size() == 15);

        // Show first and last
        cout << "First: " << library.get(0).get_title() << endl;
        cout << "Last:  " << library.get(14).get_title() << endl;

    } catch (const exception& e) {
        cerr << "ERROR loading library: " << e.what() << endl;
        return 1;
    }

    // Test 2: Load and display a playlist
    try {
        Playlist pl = io.loadPlaylist("./csv/my_test_playlist.csv");
        cout << "\nLoaded playlist: " << pl.getName() << endl;
        cout << pl << endl;
        assert(pl.getTrackCount() == 2);
        assert(pl.getName() == "My Cool Playlist");

    } catch (const exception& e) {
        cerr << "ERROR loading playlist: " << e.what() << endl;
    }

    cout << "\nAll File I/O tests PASSED!\n";
    return 0;
}