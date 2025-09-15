#pragma once
#include "Song.h"

// Nodo para la lista enlazada de canciones
struct SongNode {
    Song data;
    SongNode* next;
    SongNode(const Song& song) : data(song), next(nullptr) {}
};
// Lista enlazada de canciones
class SongLinkedList {
public:
    SongLinkedList();
    ~SongLinkedList();
    void insert(const Song& song);
    void print() const;
private:
    SongNode* head;
	// Puntero al primer nodo de la lista
};
