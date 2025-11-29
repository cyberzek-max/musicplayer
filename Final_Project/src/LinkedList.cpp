#include "../include/LinkedList.h"

using namespace std;

Linkedlist::Linkedlist() {
    head = nullptr;
}

//Copy constructor

Linkedlist::Linkedlist(const Linkedlist& other){
    head = nullptr;
    const Node* current = other.head;
    while(current != nullptr){
        add_back(current->song);
        current = current->next;
    }
}

Linkedlist& Linkedlist::operator=(const Linkedlist& other){
    if(this != &other) {
        Node* current = head;
        while(current != nullptr){
            Node*temp = current->next;
            delete current;
            current = temp;
        }

        current = other.head;
        while(current != nullptr){
            add_back(current->song);
            current = current->next;
        }
    }
    return *this;
}
bool Linkedlist::isEmpty() const {
    if (head == nullptr) return true;
    else return false;
}

int Linkedlist::Size() const {
    int size = 0;
    Node* current = head;
    while (current != nullptr) {
        size++;
        current = current->next;
    }
    return size;
}

const Song& Linkedlist::get(int index) const{
    if(Size() <= index || index < 0){
        throw out_of_range("Index is out of range!");
    }
    Node* current = head;
    for(int i = 0; i < index; ++i){
        current = current->next;
    }
    return current->song;
}

const Node* Linkedlist::get_head() const{
    return head;
}

int Linkedlist::Position(const Song& song) const {
    if(isEmpty()){
        return -1;
    }

    Node* current = head;
    int pos = 0;
    while (current != nullptr) {
        if (current->song.get_id() == song.get_id()) {
            return pos;
        }
        pos++;
        current = current->next;
    }
    return -1;
}

void Linkedlist::add_front(const Song& song) {
    Node* newNode = new Node(song);
    newNode->next = head;
    head = newNode;
}

void Linkedlist::add_back(const Song& song) {
    Node* newNode = new Node(song);
    if (isEmpty()) {
        head = newNode;
        return;
    }
    Node* current = head;
    while (current->next != nullptr) {
        current = current->next;
    }
    current->next = newNode;
}

void Linkedlist::add_at_position(int position, const Song& song) {
    if (Size() < position) throw invalid_argument("Position can't exceed size of a list!");
    if (position < 0) throw invalid_argument("Position can't be negative!");

    if (position == 0) {
        add_front(song);
        return;
    }
    
    Node* current = head;
    Node* newNode = new Node(song);

    for (int i = 0; i < position - 1; i++) {
        current = current->next;
    }

    newNode->next = current->next;
    current->next = newNode;
}

void Linkedlist::delete_node(int position) {
    if (isEmpty()) throw runtime_error("List is empty!");
    if (position < 0) throw invalid_argument("Position can't be negative");
    if (position >= Size()) throw invalid_argument("Position can't exceed size of a list!");

    if (position == 0) {
        Node* temp = head;
        head = head->next;
        delete temp;
        return;
    }
    Node* current = head;
    for (int i = 0; i < position - 1; i++) {
        current = current->next;
    }

    Node* temp = current->next;
    current->next = temp->next;
    delete temp;
}

void Linkedlist::delete_node(Song& song) {
    int position = Position(song);
    if (position == -1) throw invalid_argument("Song doesn't exist");
    delete_node(position);
}

void Linkedlist::traversal() {
    Node* current = head;
    while (current != nullptr) {
        current->song.display();
        current = current->next;
    }
}

void Linkedlist::Clear() {
    Node* current = head;
    while (current != nullptr) {
        Node* temp = current;
        current = current->next;
        delete temp;
    }
    head = nullptr;
}

Linkedlist::~Linkedlist() {
    Node* current = head;
    while (current != nullptr) {
        Node* temp = current->next;
        delete current;
        current = temp;
    }
    head = nullptr;
}

