#pragma once

#include <iostream>
#include <stdexcept>
#include "Song.h"

class Node {
public:
    Song song;
    Node* next;
    Node(Song s) : song(s) {
        next = nullptr;
    }
};

class Linkedlist {
private:
    Node* head;
public:
    Linkedlist();
    //Copy constructor

    Linkedlist(const Linkedlist& other);
    Linkedlist& operator=(const Linkedlist& other);
    
    bool isEmpty() const;
    int Size() const;
    const Song& get(int i) const;
    const Node* get_head() const;
    int Position(const Song& song) const;
    void add_front(const Song& song);
    void add_back(const Song& song);
    void add_at_position(int position, const Song& song);
    void delete_node(int position);
    void delete_node(Song& song);
    void traversal();
    void Clear();
    ~Linkedlist();
};
