#include <iostream>
#include "../include/Song.h"
#include "../include/LinkedList.h"

using namespace std;

int main() {

    cout << "Song class test:\n\n";

    Song song1(1, "Perfect", "Ed Sheeran", "Divide", 4.23, "Pop", "mp3");
    Song song2(2, "Shape of You", "Ed Sheeran", "Divide", 3.53, "Pop", "mp3");

    cout << "Song 1:\n\n";
    song1.display();
    cout << endl;

    cout << "Song 2:\n\n";
    song2.display();
    cout << endl;

    cout << "Song with empty title:\n\n";
    try {
        Song bad(3, "", "Artist", "Album", 3.0, "Pop", "mp3");
    }
    catch (const exception& e) {
        cout << "Error: " << e.what() << endl << endl;
    }

    cout << "Creating sample songs:\n\n";

    Song s1(1, "Believer", "Imagine Dragons", "Evolve", 3.24, "Rock", "mp3");
    Song s2(2, "Havana", "Camila Cabello", "Camila", 3.37, "Pop", "mp3");
    Song s3(3, "Thunder", "Imagine Dragons", "Evolve", 3.07, "Rock", "mp3");
    Song s4(4, "Faded", "Alan Walker", "Different World", 3.32, "EDM", "mp3");
    Song s5(5, "Closer", "The Chainsmokers", "Collage", 4.05, "EDM", "mp3");
    Song s6(6, "Despacito", "Luis Fonsi", "Vida", 3.48, "Latin", "mp3");
    Song s7(7, "Something Just Like This", "Coldplay", "Kaleidoscope", 4.07, "Pop", "mp3");
    Song s8(8, "Rockabye", "Clean Bandit", "What Is Love?", 4.11, "Dance", "mp3");
    Song s9(9, "New Rules", "Dua Lipa", "Dua Lipa", 3.29, "Pop", "mp3");
    Song s10(10, "Wolves", "Selena Gomez", "Single", 3.18, "Pop", "mp3");
    Song s11(11, "Friends", "Marshmello", "Single", 3.22, "EDM", "mp3");
    Song s12(12, "Let Me Love You", "DJ Snake", "Encore", 3.25, "Dance", "mp3");

    cout << "Sample songs created succesfully!\n\n";

    cout << "Linked list operations testing:\n\n";

    Linkedlist list;

    cout << "Empty: " << (list.isEmpty() ? "Yes" : "No") << endl;
    cout << "Size: " << list.Size() << endl << endl;

    //Adding songs to linkedlist
    list.add_back(s1);
    list.add_back(s2);
    list.add_front(s3);
    list.add_back(s4);

    cout << "Displaying songs in linkedlist:\n\n";
    list.traversal();
    cout << "Size: " << list.Size() << endl << endl;

    cout << "Adding song 5 to position 2:\n\n";
    list.add_at_position(2, s5);
    list.traversal();
    cout << "Size: " << list.Size() << endl << endl;

    cout << "Adding song at the end the list:\n\n";
    list.add_at_position(list.Size(), s6);  
    list.traversal();
    cout << "Size: " << list.Size() << endl << endl;

    cout << "Deleting the first song:\n\n";
    list.delete_node(0);
    list.traversal();

    cout << "Deleting song at position 2:\n\n";
    list.delete_node(2);
    list.traversal();

    cout << "Deleting song 2 by an object:\n\n";
    list.add_back(s2);
    list.delete_node(s2);
    list.traversal();

    cout << "\nClearing list and creating list with 10 songs:\n\n";
    list.Clear();
    cout << endl;

    list.add_back(s1);
    list.add_back(s2);
    list.add_back(s3);
    list.add_back(s4);
    list.add_back(s5);
    list.add_back(s6);
    list.add_back(s7);
    list.add_back(s8);
    list.add_back(s9);
    list.add_back(s10);

    cout << "Final list size: " << list.Size() << "\n\n";
    list.traversal();

    return 0;
}