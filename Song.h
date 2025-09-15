#pragma once
#include <string>
#include <vector>

// Clase Song que representa una cancion con nombre, album, artista y duracion
class Song {
public:
	Song(const std::string& Nombre, const std::string& Album, const std::string& Artista, int duration);
	static std::vector<Song> readSongs(const std::string& nombreArchivo);

	std::string getName() const;
	std::string getAlbum() const;
	std::string getArtist() const;
	int getDuration() const;

private:
	std::string name;
	std::string album;
	std::string artist;
	int duration;
};
