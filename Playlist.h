#pragma once
#include <string>
#include "SongLinkedList.h"

// Clase Playlist que contiene un nombre y una lista enlazada de canciones
class Playlist {
public:
    Playlist(const std::string& nombre);
    void addSong(const Song& song);
    void showSong() const;
    std::string getNombre() const;
private:
    std::string nombre;
    SongLinkedList canciones;
};
