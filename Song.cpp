#include <string>
#include "Song.h"
#include <vector>
#include <fstream>
#include <sstream>

//Constructor
Song::Song(const std::string& Nombre, const std::string& Album, const std::string& Artista, int duration)
	: name(Nombre), album(Album), artist(Artista), duration(duration) {
}
//Getters
std::string Song::getName() const {
	return name;
}
std::string Song::getAlbum() const {
	return album;
}
std::string Song::getArtist() const {
	return artist;
}
int Song::getDuration() const {
	return duration;
}
// Leer canciones desde un archivo txt
std::vector<Song> Song::readSongs(const std::string& nombreArchivo) {
	std::vector<Song> canciones;
	std::ifstream archivo(nombreArchivo);
	std::string linea;
	std::getline(archivo, linea); // Saltar encabezado
	while (std::getline(archivo, linea)) {
		std::istringstream iss(linea);
		std::string name, album, artist, durationStr;
		if (std::getline(iss, name, ',') &&
			std::getline(iss, album, ',') &&
			std::getline(iss, artist, ',') &&
			std::getline(iss, durationStr, ',')) {
			int duration = 0;
			size_t pos = durationStr.find(':');
			if (pos != std::string::npos) {
				int minutos = std::stoi(durationStr.substr(0, pos));
				int segundos = std::stoi(durationStr.substr(pos + 1));
				duration = minutos * 60 + segundos;
			} else {
				duration = std::stoi(durationStr);
			}
			canciones.emplace_back(name, album, artist, duration);
		}
	}
	return canciones;
}

