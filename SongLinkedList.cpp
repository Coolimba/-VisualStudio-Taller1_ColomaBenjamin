#include "SongLinkedList.h"
#include <iostream>
#include <string>
#include <fstream>

//Constructor y destructor
SongLinkedList::SongLinkedList() : head(nullptr) {}

SongLinkedList::~SongLinkedList() {
    SongNode* current = head;
    while (current) {
        SongNode* toDelete = current;
        current = current->next;
        delete toDelete;
        
    }
}
// Insertar una cancion al inicio de la lista
void SongLinkedList::insert(const Song& song) {
    SongNode* newNode = new SongNode(song);
    newNode->next = head;
    head = newNode;
}
// Imprimir todas las canciones en la lista
void SongLinkedList::print() const {
    SongNode* current = head;
    while (current) {
        std::cout << "Cancion: " << current->data.getName() << ", Album: " << current->data.getAlbum() << ", Artista: " << current->data.getArtist() << ", Duracion: " << current->data.getDuration() << std::endl;
        current = current->next;
    }
}
