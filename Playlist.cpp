#include "Playlist.h"

// Constructor
Playlist::Playlist(const std::string& nombre) : nombre(nombre) {}

// Agregar una cancion a la playlist
void Playlist::addSong(const Song& song) {
    canciones.insert(song);
}
// Mostrar todas las canciones en la playlist
void Playlist::showSong() const {
    canciones.print();
}
// Devuelve el nombre de la playlist
std::string Playlist::getNombre() const {
    return nombre;
}
