#include "menu.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include "User.h"
#include "Playlist.h"
#include "Song.h"

//Lista global de playlists
std::vector<Playlist> playlists;

// Mostrar el menu principal
void showMainMenu() {
    while (true) {
        std::cout << "Menu Principal" << std::endl;
        std::cout << "1. Iniciar Sesion" << std::endl;
        std::cout << "2. Registrarse" << std::endl;
        std::cout << "3. Salir" << std::endl;
        std::cout << "Seleccione una opcion: ";
        int option;
        std::cin >> option;
        if (option == 1) {
            signIn(User::readUsers("users.txt"));
            break; 
        }
        else if (option == 2) {
            registers();
        }
        else if (option == 3) {
            std::cout << "Saliendo del programa" << std::endl;
            exit(0);
        }
        else {
            std::cout << "Opcion invalida." << std::endl;
        }
    }
}
//iniciar sesion
void signIn(const std::vector<User>& usuarios) {
    std::string username, password;
    std::cout << "Ingrese su nombre de usuario: ";
    std::cin >> username;
    std::cout << "Ingrese su contrasena: ";
    std::cin >> password;
    for (const auto& user : usuarios) {
        if (user.getUsername() == username && user.getPassword() == password) {
            std::cout << "Bienvenido" << std::endl;
            showUserMenu();
            return;
        }
    }
    std::cout << "Error al iniciar" << std::endl;
}
// Registrar usuarios nuevos
void registers() {
    std::vector<User> usuarios = User::readUsers("users.txt");
    std::string username, email, password, password2;
    bool singleName = false, validPass = false;
	//Validar usuario unico y contrasena valida
    do {
        std::cout << "Ingrese su nombre de usuario: ";
        std::cin >> username;
        singleName = true;
        for (const auto& u : usuarios) {
            if (u.getUsername() == username) {
                singleName = false;
                std::cout << "Nombre ya registrado" << username << std::endl;
                break;
            }
        }
    } while (!singleName);

	//Verificar que la contrasena tenga al menos un numero, una mayuscula y un signo
    do {
        std::cout << "Ingrese su contrasena: ";
        std::cin >> password;
        std::cout << "Repita su contrasena: ";
        std::cin >> password2;
        validPass = false;
        bool tieneNum = false, tieneMayus = false, tieneSigno = false;
        for (char c : password) {
            if (isdigit(c)) tieneNum = true;
            if (isupper(c)) tieneMayus = true;
            if (!isalnum(c)) tieneSigno = true;
        }
        validPass = (tieneNum && tieneMayus && tieneSigno && password == password2);
        if (!validPass) std::cout << "Debe tener al menos un numero, una mayuscula, un signo" << std::endl;
    } while (!validPass);
    //Busca el ultimo ID
    std::ifstream readFile("users.txt");
    std::string linea, lastLine;
    std::getline(readFile, linea);
    while (std::getline(readFile, linea)) {
        if (!linea.empty()) lastLine = linea;
    }
    int newId = 1;
    if (!lastLine.empty()) {
        std::istringstream iss(lastLine);
        std::string idStr;
        if (std::getline(iss, idStr, ',')) {
            newId = std::stoi(idStr) + 1;
        }
    }
    readFile.close();
	// Guarda el nuevo usuario
    std::ofstream archivo("users.txt", std::ios::app);
    archivo << newId << "," << username << "," << email << "," << password << "\n";
    archivo.close();
    std::cout << "Usuario registrado" << std::endl;
    showMainMenu();
}
//Menu que aparece despues de iniciar sesion
void showUserMenu() {
    while (true) {
        std::cout << "Menu de Usuario" << std::endl;
        std::cout << "1. Crear Playlist" << std::endl;
        std::cout << "2. Agregar Cancion a Playlist" << std::endl;
        std::cout << "3. Ver Playlists" << std::endl;
        std::cout << "4. Cerrar Sesion" << std::endl;
        std::cout << "Seleccione una opcion: ";
        int opcion;
        std::cin >> opcion;
        if (opcion == 1) {
            createPlaylist();
        }
        else if (opcion == 2) {
            addSongPlaylist();
        }
        else if (opcion == 3) {
            showPlaylist();
        }
        else if (opcion == 4) {
            std::cout << "Vuelve pronto" << std::endl;
            break;
        }
        else {
            std::cout << "Opcion invalida." << std::endl;
        }
    }
}
// Crear una nueva playlist (si no hay mas de 3)
void createPlaylist() {
    if(playlists.size() >= 3){
        std::cout << "Tienes el maximo de playlist (3)" << std::endl;
        return;
	}
    std::string nombre;
    std::cout << "Ingrese el nombre de la playlist: ";
    std::cin >> nombre;
    Playlist nuevaPlaylist(nombre);
    playlists.push_back(nuevaPlaylist);
    std::cout << "Playlist creada" << std::endl;
}
//Agregar una cancion a una playlist existente
void addSongPlaylist() {
    if (playlists.empty()) {
        std::cout << "No hay playlists creadas" << std::endl;
        return;
    }
	//Mostrar las playlists disponibles
    std::cout << "Playlists disponibles:" << std::endl;
    for (size_t i = 0; i < playlists.size(); ++i) {
        std::cout << i + 1 << ". " << playlists[i].getNombre() << std::endl;
    }
	//Seleccionar la playlist
    std::cout << "Seleccione el numero de la playlist: ";
    size_t ii;
    std::cin >> ii;
    if (ii < 1 || ii > playlists.size()) {
        std::cout << "Opcion invalida" << std::endl;
        return;
    }
	
    std::vector<Song> canciones = Song::readSongs("canciones.txt");
    if (canciones.empty()) {
        std::cout << "No hay canciones disponibles en canciones.txt" << std::endl;
        return;
    }
    //Mostrar las canciones disponibles
    std::cout << "Canciones disponibles:" << std::endl;
    for (size_t i = 0; i < canciones.size(); ++i) {
        std::cout << i + 1 << ". " << canciones[i].getName() << " | " << canciones[i].getAlbum() << " | " << canciones[i].getArtist() << " | " << canciones[i].getDuration() << "s" << std::endl;
    }
	//Seleccionar la cancion
    std::cout << "Seleccione el numero de la cancion a agregar: ";
    size_t songIndex;
    std::cin >> songIndex;
    if (songIndex < 1 || songIndex > canciones.size()) {
        std::cout << "Opcion invalida" << std::endl;
        return;
    }
	//Agregar la cancion a la playlist seleccionada
    Song selectedSong = canciones[songIndex - 1];
    playlists[ii - 1].addSong(selectedSong);
    std::cout << "Cancion agregada" << std::endl;
}
//Mostrar todas las playlists y sus canciones
void showPlaylist() {
    if (playlists.empty()) {
        std::cout << "No hay playlists creadas" << std::endl;
        return;
    }
    for (const auto& pl : playlists) {
        std::cout << "Playlist: " << pl.getNombre() << std::endl;
        pl.showSong();
    }
}

